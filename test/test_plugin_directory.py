"""Isolated black-box regression tests for shvi_open_directory.

Run from the project root after building the x64 Release runtime:
    py -3 test/test_plugin_directory.py -v

The suite copies the runtime DLL and manifest into a temporary directory, adds
only a synthetic executable fingerprint there, and never executes that file or
a game. It compiles independent x64 fixture plugins into the temporary tree;
all updates are synthetic ABI calls and do not require the Coordinates sample.
"""

from __future__ import annotations

import argparse
import ctypes
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest


ABI_VERSION = 1
SNAPSHOT_NO_PLAYER = 1
SNAPSHOT_UNAVAILABLE = 2

OPEN_OK = 0
OPEN_INVALID_ARGUMENT = -1
OPEN_ABI_MISMATCH = -2
OPEN_BUSY = -3
OPEN_MANIFEST_ERROR = -4
OPEN_UNSUPPORTED_BUILD = -5
OPEN_EXECUTABLE_IO_ERROR = -6
OPEN_PLUGIN_LOAD_FAILED = -7
OPEN_PLUGIN_ABI_MISMATCH = -8
OPEN_PLUGIN_START_FAILED = -9
OPEN_PLUGIN_DIRECTORY_ERROR = -11
ERROR_ACCESS_DENIED = 5
ERROR_DIRECTORY = 267

PROJECT_ROOT = Path(__file__).resolve().parents[1]
FIXTURE_SOURCE = Path(__file__).with_name("plugin_directory_fixture.cpp")
CONFIG: dict[str, Path | None] = {"dll": None}


class CoordinatesHudSample(ctypes.Structure):
    _fields_ = [
        ("state", ctypes.c_int32),
        ("x", ctypes.c_float),
        ("y", ctypes.c_float),
        ("z", ctypes.c_float),
    ]


# Runtime callbacks use the SDK's __cdecl convention.
CoordinatesHudCallback = ctypes.CFUNCTYPE(
    None, ctypes.POINTER(CoordinatesHudSample)
)
PluginReportCallback = ctypes.CFUNCTYPE(
    None, ctypes.c_wchar_p, ctypes.c_int32
)


def _bind(runtime: ctypes.CDLL, name: str, argtypes: list[object], restype: object):
    function = getattr(runtime, name)
    function.argtypes = argtypes
    function.restype = restype
    return function


def _null_callback(callback_type):
    """Build a typed null function pointer; ctypes rejects bare None here."""
    return ctypes.cast(None, callback_type)


def _read_events(path: Path) -> list[str]:
    if not path.exists():
        return []
    return path.read_text(encoding="ascii").splitlines()


class PluginDirectoryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        if os.name != "nt" or ctypes.sizeof(ctypes.c_void_p) != 8:
            raise unittest.SkipTest("plugin-directory ABI tests require 64-bit Windows")

        dll = CONFIG["dll"]
        if dll is None:
            raise unittest.SkipTest("runtime DLL path was not configured")
        if not dll.is_file():
            raise unittest.SkipTest(f"build the x64 runtime first; DLL not found: {dll}")
        manifest = dll.parent / "supported_builds.tsv"
        if not manifest.is_file():
            raise unittest.SkipTest(f"runtime manifest not found: {manifest}")
        if not FIXTURE_SOURCE.is_file():
            raise FileNotFoundError(f"validation plugin source is missing: {FIXTURE_SOURCE}")

        compiler = shutil.which("cl.exe") or shutil.which("cl")
        if compiler is None:
            raise unittest.SkipTest(
                "MSVC x64 compiler is not on PATH; run from an x64 Visual Studio developer shell"
            )

        cls._artifacts = tempfile.TemporaryDirectory(prefix="shvi-plugin-dir-fixtures-")
        cls.fixture_dir = Path(cls._artifacts.name)
        cls.fixture_plugins: dict[str, Path] = {}
        source_body = FIXTURE_SOURCE.read_text(encoding="utf-8")

        variants = {
            "alpha": (0, 0),
            "bravo": (0, 0),
            "zulu": (0, 0),
            "start-failure": (-123, 0),
            "bad-api": (0, 1),
        }
        for name, (start_status, bad_api) in variants.items():
            source = cls.fixture_dir / f"{name}.cpp"
            output = cls.fixture_dir / f"{name}.dll"
            preamble = (
                f'#define SHVI_QA_PLUGIN_ID "{name}"\n'
                f"#define SHVI_QA_START_STATUS {start_status}\n"
                f"#define SHVI_QA_BAD_API_TABLE {bad_api}\n"
            )
            source.write_text(preamble + source_body, encoding="utf-8")
            command = [
                compiler,
                "/nologo",
                "/LD",
                "/EHsc",
                "/std:c++17",
                "/utf-8",
                "/D",
                "SHVI_BUILD_PLUGIN=1",
                "/I",
                str(PROJECT_ROOT / "sdk"),
                str(source),
                "/link",
                "/MACHINE:X64",
                f"/OUT:{output}",
            ]
            result = subprocess.run(
                command,
                cwd=cls.fixture_dir,
                capture_output=True,
                text=True,
                encoding="utf-8",
                errors="replace",
                check=False,
            )
            if result.returncode != 0 or not output.is_file():
                raise RuntimeError(
                    "could not compile the x64 plugin-directory fixture:\n"
                    + result.stdout
                    + result.stderr
                )
            cls.fixture_plugins[name] = output

        cls.dll_path = dll.resolve(strict=True)
        cls.manifest_path = manifest.resolve(strict=True)
        cls._kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
        cls._kernel32.FreeLibrary.argtypes = [ctypes.c_void_p]
        cls._kernel32.FreeLibrary.restype = ctypes.c_int

    @classmethod
    def tearDownClass(cls) -> None:
        if hasattr(cls, "_artifacts"):
            cls._artifacts.cleanup()

    def setUp(self) -> None:
        self._temporary = tempfile.TemporaryDirectory(prefix="shvi-plugin-directory-qa-")
        self.root = Path(self._temporary.name)
        self.runtime_dir = self.root / "runtime"
        self.runtime_dir.mkdir()

        # The runtime resolves supported_builds.tsv beside its own DLL. Give
        # this test-only copy a fingerprint for inert bytes: it is never run.
        copied_dll = self.runtime_dir / self.dll_path.name
        shutil.copy2(self.dll_path, copied_dll)
        self.manifest_path_bytes = self.manifest_path.read_bytes()
        (self.runtime_dir / self.manifest_path.name).write_bytes(self.manifest_path_bytes)
        self.game_identity = self.root / "synthetic-game-identity.exe"
        self.game_identity.write_bytes(b"SHVI QA identity only; never execute\n")
        self.game_digest = hashlib.sha256(self.game_identity.read_bytes()).hexdigest()
        self._restore_manifest()

        self.runtime = ctypes.CDLL(str(copied_dll), use_last_error=True)
        self.open_directory = _bind(
            self.runtime,
            "shvi_open_directory",
            [
                ctypes.c_uint32,
                ctypes.c_wchar_p,
                ctypes.c_wchar_p,
                ctypes.c_wchar_p,
                CoordinatesHudCallback,
                PluginReportCallback,
            ],
            ctypes.c_int32,
        )
        self.update_runtime = _bind(
            self.runtime,
            "shvi_update",
            [
                ctypes.c_uint64,
                ctypes.c_int32,
                ctypes.c_int32,
                ctypes.c_float,
                ctypes.c_float,
                ctypes.c_float,
            ],
            None,
        )
        self.close_runtime = _bind(self.runtime, "shvi_close", [], None)
        self._session_open = False

    def tearDown(self) -> None:
        try:
            self.close_runtime()
        finally:
            # Release the copied runtime before TemporaryDirectory removes it.
            handle = getattr(self.runtime, "_handle", 0)
            if handle:
                self._kernel32.FreeLibrary(handle)
                self.runtime._handle = 0
            self._temporary.cleanup()

    def _restore_manifest(self) -> None:
        manifest = self.runtime_dir / self.manifest_path.name
        data = self.manifest_path_bytes
        if data and not data.endswith((b"\n", b"\r")):
            data += b"\n"
        data += f"{self.game_digest}\tqa.synthetic\n".encode("ascii")
        manifest.write_bytes(data)

    def _compile_fixture_copy(self, plugin_dir: Path, fixture: str, filename: str) -> Path:
        plugin_dir.mkdir(parents=True, exist_ok=True)
        destination = plugin_dir / filename
        shutil.copy2(self.fixture_plugins[fixture], destination)
        return destination

    def _open(
        self,
        plugin_dir: Path,
        log_dir: Path,
        reports: list[tuple[str, int]],
        *,
        abi: int = ABI_VERSION,
        game_exe: Path | None = None,
        hud: CoordinatesHudCallback | None = None,
    ) -> int:
        report_callback = PluginReportCallback(
            lambda name, status: reports.append((name, status))
        )
        # Keep the callback strongly referenced for the synchronous open call.
        self._report_callback = report_callback
        return self.open_directory(
            abi,
            str(game_exe or self.game_identity),
            str(plugin_dir),
            str(log_dir),
            _null_callback(CoordinatesHudCallback) if hud is None else hud,
            report_callback,
        )

    def _directories(self, name: str) -> tuple[Path, Path, Path]:
        root = self.root / name
        plugins = root / "plugins"
        logs = root / "logs"
        plugins.mkdir(parents=True)
        logs.mkdir(parents=True)
        return root, plugins, logs

    def test_empty_and_missing_plugin_directories(self) -> None:
        _, empty_plugins, logs = self._directories("empty")
        reports: list[tuple[str, int]] = []

        # An existing empty directory is a valid no-plugin session.
        self.assertEqual(self._open(empty_plugins, logs, reports), OPEN_OK)
        self.assertEqual(reports, [])
        self.update_runtime(10, SNAPSHOT_UNAVAILABLE, 0, 0.0, 0.0, 0.0)
        self.close_runtime()
        self.close_runtime()
        self.assertEqual(reports, [])

        # Both callbacks are optional in the directory ABI.
        self.assertEqual(
            self.open_directory(
                ABI_VERSION,
                str(self.game_identity),
                str(empty_plugins),
                str(logs),
                _null_callback(CoordinatesHudCallback),
                _null_callback(PluginReportCallback),
            ),
            OPEN_OK,
        )
        self.close_runtime()

        missing = self.root / "does-not-exist"
        # A missing path is deliberately a valid empty session, per the ABI.
        self.assertEqual(self._open(missing, logs, reports), OPEN_OK)
        self.assertEqual(reports, [])
        self.assertEqual(self._open(empty_plugins, logs, reports), OPEN_BUSY)
        self.close_runtime()

        not_a_directory = self.root / "not-a-directory"
        not_a_directory.write_text("ordinary file", encoding="ascii")
        self.assertEqual(
            self._open(not_a_directory, logs, reports), OPEN_PLUGIN_DIRECTORY_ERROR
        )
        self.assertEqual(ctypes.get_last_error(), ERROR_DIRECTORY)
        self.assertEqual(reports, [])

    def test_inaccessible_plugin_directory_error(self) -> None:
        _, _, logs = self._directories("inaccessible")
        blocked_plugins = self.root / "inaccessible" / "blocked-plugins"
        blocked_plugins.mkdir()
        icacls = shutil.which("icacls.exe") or shutil.which("icacls")
        if icacls is None:
            self.skipTest("icacls is required to create a deterministic access-denied directory")

        def run_icacls(*arguments: str) -> subprocess.CompletedProcess[str]:
            return subprocess.run(
                [icacls, str(blocked_plugins), *arguments],
                capture_output=True,
                text=True,
                encoding="utf-8",
                errors="replace",
                check=False,
            )

        # Everyone's read/execute deny makes FindFirstFileW fail with
        # ERROR_ACCESS_DENIED while leaving this test able to restore its ACL.
        deny = run_icacls("/deny", "*S-1-1-0:(RX)")
        if deny.returncode != 0:
            self.skipTest(
                "could not apply a test-only access-denied ACL:\n" + deny.stdout + deny.stderr
            )

        reports: list[tuple[str, int]] = []
        try:
            self.assertEqual(
                self._open(blocked_plugins, logs, reports), OPEN_PLUGIN_DIRECTORY_ERROR
            )
            self.assertEqual(ctypes.get_last_error(), ERROR_ACCESS_DENIED)
            self.assertEqual(reports, [])
        finally:
            restore = run_icacls("/remove:d", "*S-1-1-0")
            if restore.returncode != 0:
                raise RuntimeError(
                    "could not restore the test directory ACL:\n"
                    + restore.stdout
                    + restore.stderr
                )

    def test_arguments_manifest_and_executable_error_codes(self) -> None:
        _, plugins, logs = self._directories("errors")
        reports: list[tuple[str, int]] = []
        callback = PluginReportCallback(lambda name, status: reports.append((name, status)))
        self._report_callback = callback

        self.assertEqual(
            self.open_directory(ABI_VERSION + 1, str(self.game_identity), str(plugins),
                               str(logs), _null_callback(CoordinatesHudCallback), callback),
            OPEN_ABI_MISMATCH,
        )
        self.assertEqual(
            self.open_directory(ABI_VERSION, None, str(plugins), str(logs),
                                _null_callback(CoordinatesHudCallback), callback),
            OPEN_INVALID_ARGUMENT,
        )
        self.assertEqual(
            self.open_directory(ABI_VERSION, str(self.game_identity), "", str(logs),
                                _null_callback(CoordinatesHudCallback), callback),
            OPEN_INVALID_ARGUMENT,
        )
        self.assertEqual(reports, [])

        missing_exe = self.root / "missing.exe"
        self.assertEqual(
            self._open(plugins, logs, reports, game_exe=missing_exe),
            OPEN_EXECUTABLE_IO_ERROR,
        )
        unsupported_exe = self.root / "unsupported.exe"
        unsupported_exe.write_bytes(b"not a supported game build\n")
        self.assertEqual(
            self._open(plugins, logs, reports, game_exe=unsupported_exe),
            OPEN_UNSUPPORTED_BUILD,
        )

        (self.runtime_dir / self.manifest_path.name).write_text(
            "malformed manifest row\n", encoding="ascii"
        )
        self.assertEqual(self._open(plugins, logs, reports), OPEN_MANIFEST_ERROR)
        self.assertEqual(reports, [])

    def test_mixed_plugins_are_sorted_reported_and_isolated(self) -> None:
        _, plugins, logs = self._directories("mixed")
        self._compile_fixture_copy(plugins, "alpha", "Alpha.asi")
        self._compile_fixture_copy(plugins, "bravo", "bravo.ASI")
        self._compile_fixture_copy(plugins, "bad-api", "M-bad-api.AsI")
        (plugins / "N-broken.AsI").write_bytes(b"not a PE image\n")
        self._compile_fixture_copy(plugins, "start-failure", "S-start-failure.asi")
        self._compile_fixture_copy(plugins, "zulu", "Zulu.aSi")
        (plugins / "ignored.dll").write_bytes(b"not an ASI candidate\n")
        (plugins / "notes.txt").write_text("ignored", encoding="ascii")

        reports: list[tuple[str, int]] = []
        self.assertEqual(self._open(plugins, logs, reports), OPEN_OK)
        self.assertEqual(
            [name for name, _ in reports],
            [
                "Alpha.asi", "bravo.ASI", "M-bad-api.AsI", "N-broken.AsI",
                "S-start-failure.asi", "Zulu.aSi",
            ],
        )
        self.assertEqual(
            [status for _, status in reports],
            [OPEN_OK, OPEN_OK, OPEN_PLUGIN_ABI_MISMATCH, OPEN_PLUGIN_LOAD_FAILED,
             OPEN_PLUGIN_START_FAILED, OPEN_OK],
        )

        report_count = len(reports)
        self.assertEqual(self._open(plugins, logs, reports), OPEN_BUSY)
        self.assertEqual(len(reports), report_count, "busy open must not report plugins")

        events_path = logs / "plugin-directory.events"
        self.assertEqual(
            _read_events(events_path),
            [
                "start|alpha", "start|bravo", "start|start-failure",
                "stop|start-failure", "start|zulu",
            ],
        )

        # State-only synthetic input proves the runtime reaches every healthy
        # plugin update callback without requiring coordinates or a live game.
        self.update_runtime(42, SNAPSHOT_NO_PLAYER, 0, 0.0, 0.0, 0.0)
        self.close_runtime()
        first_session = _read_events(events_path)
        self.assertEqual(
            first_session[:8],
            [
                "start|alpha", "start|bravo", "start|start-failure",
                "stop|start-failure", "start|zulu",
                "update|alpha|42|1", "update|bravo|42|1", "update|zulu|42|1",
            ],
        )
        for plugin_id in ("alpha", "bravo", "zulu"):
            self.assertEqual(
                sum(event == f"stop|{plugin_id}" for event in first_session), 1
            )
        self.assertEqual(first_session[-3:], ["stop|zulu", "stop|bravo", "stop|alpha"])

        # Closing twice and updating after close must not call a plugin. A new
        # open creates a fresh session, which accepts a lower first sequence.
        self.close_runtime()
        before_late_update = _read_events(events_path)
        self.update_runtime(43, SNAPSHOT_NO_PLAYER, 0, 0.0, 0.0, 0.0)
        self.assertEqual(_read_events(events_path), before_late_update)

        reopened_reports: list[tuple[str, int]] = []
        self.assertEqual(self._open(plugins, logs, reopened_reports), OPEN_OK)
        self.assertEqual(
            [status for _, status in reopened_reports],
            [OPEN_OK, OPEN_OK, OPEN_PLUGIN_ABI_MISMATCH, OPEN_PLUGIN_LOAD_FAILED,
             OPEN_PLUGIN_START_FAILED, OPEN_OK],
        )
        self.update_runtime(1, SNAPSHOT_UNAVAILABLE, 0, 0.0, 0.0, 0.0)
        self.close_runtime()

        all_events = _read_events(events_path)
        for plugin_id in ("alpha", "bravo", "zulu"):
            self.assertEqual(
                [event for event in all_events if event.split("|")[1] == plugin_id],
                [
                    f"start|{plugin_id}",
                    f"update|{plugin_id}|42|1",
                    f"stop|{plugin_id}",
                    f"start|{plugin_id}",
                    f"update|{plugin_id}|1|2",
                    f"stop|{plugin_id}",
                ],
            )

def _parse_args(argv: list[str]) -> tuple[argparse.Namespace, list[str]]:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--dll",
        type=Path,
        default=PROJECT_ROOT / "build" / "release" / "runtime" / "GlossHookVI.dll",
        help="x64 runtime DLL (default: %(default)s)",
    )
    options, unittest_args = parser.parse_known_args(argv)
    return options, unittest_args


if __name__ == "__main__":
    options, unittest_args = _parse_args(sys.argv[1:])
    CONFIG["dll"] = options.dll
    unittest.main(argv=[sys.argv[0], *unittest_args])
