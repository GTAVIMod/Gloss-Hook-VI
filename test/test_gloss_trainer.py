"""Windows x64 ABI and lifecycle checks for the compiled GlossTrainer ASI.

Run from the project root after building GlossHookVI.dll and GlossTrainer.asi:
    py -3 test/test_gloss_trainer.py -v

The tests load the real ASI into this Python process and exercise its ABI,
lifecycle, hidden-overlay behavior, and the absence of a plugin-owned panel
window. Visible rendering and navigation are covered by GlossTrainerOverlayTests
using injected input and captured ImGui pixels. Runtime loader tests use an
inert synthetic executable only for its manifest hash.
"""

from __future__ import annotations

import argparse
import ctypes
import hashlib
import os
from pathlib import Path
import shutil
import sys
import tempfile
import time
import unittest


ABI_VERSION = 1
SNAPSHOT_VALID = 0
SNAPSHOT_UNAVAILABLE = 2
OPEN_OK = 0
OPEN_ABI_MISMATCH = -2
PANEL_CLASS = "GlossTrainer.Panel.v1"
NO_PANEL_WAIT_SECONDS = 2.0
OVERLAY_TEST_WIDTH = 1280
OVERLAY_TEST_HEIGHT = 720
OVERLAY_USER_COOKIE = 0x47544E52

PROJECT_ROOT = Path(__file__).resolve().parents[1]
CONFIG: dict[str, Path | None] = {"asi": None, "runtime": None}


class PluginSnapshot(ctypes.Structure):
    _fields_ = [
        ("update_seq", ctypes.c_uint64),
        ("state", ctypes.c_int32),
        ("ped", ctypes.c_int32),
        ("x", ctypes.c_float),
        ("y", ctypes.c_float),
        ("z", ctypes.c_float),
        ("reserved", ctypes.c_uint32),
    ]


class PluginStartInfo(ctypes.Structure):
    _fields_ = [
        ("struct_size", ctypes.c_uint32),
        ("abi_version", ctypes.c_uint32),
        ("session", ctypes.c_char_p),
        ("build", ctypes.c_char_p),
        ("log_dir", ctypes.c_wchar_p),
    ]


PluginStartFn = ctypes.CFUNCTYPE(
    ctypes.c_int32,
    ctypes.POINTER(PluginStartInfo),
    ctypes.POINTER(ctypes.c_void_p),
)
PluginUpdateFn = ctypes.CFUNCTYPE(
    None, ctypes.c_void_p, ctypes.POINTER(PluginSnapshot)
)
PluginStopFn = ctypes.CFUNCTYPE(None, ctypes.c_void_p)
TrainerCommandFn = ctypes.CFUNCTYPE(
    ctypes.c_int32, ctypes.c_uint32, ctypes.c_int32
)


class PluginApi(ctypes.Structure):
    _fields_ = [
        ("struct_size", ctypes.c_uint32),
        ("abi_version", ctypes.c_uint32),
        ("start", PluginStartFn),
        ("update", PluginUpdateFn),
        ("stop", PluginStopFn),
    ]


class OverlayImage(ctypes.Structure):
    _fields_ = [
        ("x", ctypes.c_uint32),
        ("y", ctypes.c_uint32),
        ("width", ctypes.c_uint32),
        ("height", ctypes.c_uint32),
        ("stride", ctypes.c_uint32),
        ("revision", ctypes.c_uint64),
        ("rgba", ctypes.POINTER(ctypes.c_uint8)),
    ]


OverlaySinkFn = ctypes.CFUNCTYPE(
    None, ctypes.c_void_p, ctypes.POINTER(OverlayImage)
)
PluginRenderOverlayFn = ctypes.CFUNCTYPE(
    None,
    ctypes.c_void_p,
    ctypes.c_uint32,
    ctypes.c_uint32,
    OverlaySinkFn,
    ctypes.c_void_p,
)
RuntimeRenderOverlayFn = ctypes.CFUNCTYPE(
    None,
    ctypes.c_uint32,
    ctypes.c_uint32,
    OverlaySinkFn,
    ctypes.c_void_p,
)


class HudSample(ctypes.Structure):
    _fields_ = [
        ("state", ctypes.c_int32),
        ("x", ctypes.c_float),
        ("y", ctypes.c_float),
        ("z", ctypes.c_float),
    ]


HudCallback = ctypes.CFUNCTYPE(None, ctypes.POINTER(HudSample))
PluginReportCallback = ctypes.CFUNCTYPE(
    None, ctypes.c_wchar_p, ctypes.c_int32
)


def null_callback(callback_type):
    return ctypes.cast(None, callback_type)


class WindowProbe:
    """Enumerate only matching top-level windows owned by this test process."""

    _WINFUNCTYPE = getattr(ctypes, "WINFUNCTYPE", ctypes.CFUNCTYPE)
    _ENUM_PROC = _WINFUNCTYPE(
        ctypes.c_int, ctypes.c_void_p, ctypes.c_ssize_t
    )

    def __init__(self) -> None:
        self.user32 = ctypes.WinDLL("user32", use_last_error=True)
        self.kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
        self.user32.EnumWindows.argtypes = [self._ENUM_PROC, ctypes.c_ssize_t]
        self.user32.EnumWindows.restype = ctypes.c_int
        self.user32.GetWindowThreadProcessId.argtypes = [
            ctypes.c_void_p,
            ctypes.POINTER(ctypes.c_ulong),
        ]
        self.user32.GetWindowThreadProcessId.restype = ctypes.c_ulong
        self.user32.GetClassNameW.argtypes = [
            ctypes.c_void_p,
            ctypes.POINTER(ctypes.c_wchar),
            ctypes.c_int,
        ]
        self.user32.GetClassNameW.restype = ctypes.c_int
        self.user32.IsWindowVisible.argtypes = [ctypes.c_void_p]
        self.user32.IsWindowVisible.restype = ctypes.c_int
        self.kernel32.GetCurrentProcessId.argtypes = []
        self.kernel32.GetCurrentProcessId.restype = ctypes.c_ulong

    def matching_panels(self) -> list[tuple[int, bool]]:
        process_id = self.kernel32.GetCurrentProcessId()
        matches: list[tuple[int, bool]] = []

        @self._ENUM_PROC
        def visit(hwnd: int, _lparam: int) -> int:
            owner = ctypes.c_ulong()
            if self.user32.GetWindowThreadProcessId(
                hwnd, ctypes.byref(owner)
            ) == 0 or owner.value != process_id:
                return 1

            class_name = ctypes.create_unicode_buffer(256)
            self.user32.GetClassNameW(hwnd, class_name, len(class_name))
            if class_name.value == PANEL_CLASS:
                matches.append(
                    (int(hwnd), bool(self.user32.IsWindowVisible(hwnd)))
                )
            return 1

        self.user32.EnumWindows(visit, 0)
        return matches


WINDOWS = WindowProbe() if os.name == "nt" else None


def assert_no_panel_windows(
    test: unittest.TestCase, timeout: float = NO_PANEL_WAIT_SECONDS
) -> None:
    deadline = time.monotonic() + timeout
    panels: list[tuple[int, bool]] = []
    while time.monotonic() < deadline:
        assert WINDOWS is not None
        panels = WINDOWS.matching_panels()
        if not panels:
            return
        time.sleep(0.025)
    test.assertEqual(
        panels, [],
        "GlossTrainer must render through the host sink without a panel HWND",
    )


class OverlayCapture:
    """Copy callback-owned image bytes before the host render call returns."""

    def __init__(self) -> None:
        self.frames: list[dict[str, object]] = []
        self.callback_error: str | None = None
        self.callback = OverlaySinkFn(self._receive)

    def _receive(
        self, user: int | None, image_pointer: ctypes.POINTER(OverlayImage)
    ) -> None:
        try:
            if not image_pointer:
                self.callback_error = "sink received a null image pointer"
                return
            image = image_pointer.contents
            width, height, stride = image.width, image.height, image.stride
            byte_count = stride * height
            if not image.rgba:
                pixels = b""
            elif byte_count > OVERLAY_TEST_WIDTH * OVERLAY_TEST_HEIGHT * 8:
                self.callback_error = f"implausible image byte count: {byte_count}"
                pixels = b""
            else:
                pixels = ctypes.string_at(image.rgba, byte_count)
            self.frames.append(
                {
                    "user": user,
                    "x": image.x,
                    "y": image.y,
                    "width": width,
                    "height": height,
                    "stride": stride,
                    "revision": image.revision,
                    "rgba": pixels,
                }
            )
        except BaseException as exc:
            # Exceptions must not escape through a C callback.
            self.callback_error = f"{type(exc).__name__}: {exc}"


def capture_plugin_overlay(
    render: ctypes._CFuncPtr,
    context: ctypes.c_void_p,
    width: int = OVERLAY_TEST_WIDTH,
    height: int = OVERLAY_TEST_HEIGHT,
) -> OverlayCapture:
    capture = OverlayCapture()
    render(
        context,
        width,
        height,
        capture.callback,
        ctypes.c_void_p(OVERLAY_USER_COOKIE),
    )
    return capture


def capture_runtime_overlay(
    render: ctypes._CFuncPtr,
    width: int = OVERLAY_TEST_WIDTH,
    height: int = OVERLAY_TEST_HEIGHT,
) -> OverlayCapture:
    capture = OverlayCapture()
    render(
        width,
        height,
        capture.callback,
        ctypes.c_void_p(OVERLAY_USER_COOKIE),
    )
    return capture


def assert_overlay_hidden(
    test: unittest.TestCase, render_once, duration: float = 0.12
) -> None:
    deadline = time.monotonic() + duration
    while time.monotonic() < deadline:
        capture = render_once()
        test.assertIsNone(capture.callback_error)
        test.assertEqual(
            capture.frames, [],
            "hidden or unfocused menu must not call the overlay sink",
        )
        time.sleep(0.01)


def make_start_info(
    log_dir: Path, session_id: str, abi_version: int = ABI_VERSION
) -> tuple[PluginStartInfo, tuple[bytes, bytes, str]]:
    session = session_id.encode("ascii")
    build = b"qa.synthetic"
    log_path = str(log_dir)
    info = PluginStartInfo(
        ctypes.sizeof(PluginStartInfo),
        abi_version,
        session,
        build,
        log_path,
    )
    # Keep all pointer backing storage alive for the full callback invocation.
    return info, (session, build, log_path)


def require_windows_x64() -> None:
    if os.name != "nt" or ctypes.sizeof(ctypes.c_void_p) != 8:
        raise unittest.SkipTest("GlossTrainer black-box checks require Windows x64")


class GlossTrainerDirectTests(unittest.TestCase):
    """Exercise both plugin entry points without loading the runtime DLL."""

    @classmethod
    def setUpClass(cls) -> None:
        require_windows_x64()
        cls.asi_path = CONFIG["asi"]
        if cls.asi_path is None or not cls.asi_path.is_file():
            raise FileNotFoundError(
                f"GlossTrainer ASI not found: {cls.asi_path}"
            )
        cls.module = ctypes.CDLL(str(cls.asi_path))
        cls.get_api = cls.module.shvi_plugin_get_api
        cls.get_api.argtypes = [
            ctypes.c_uint32,
            ctypes.POINTER(PluginApi),
        ]
        cls.get_api.restype = ctypes.c_int32
        cls.start_with_trainer = cls.module.shvi_plugin_start_with_trainer
        cls.start_with_trainer.argtypes = [
            ctypes.POINTER(PluginStartInfo),
            ctypes.POINTER(ctypes.c_void_p),
            TrainerCommandFn,
        ]
        cls.start_with_trainer.restype = ctypes.c_int32
        cls.kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
        cls.kernel32.FreeLibrary.argtypes = [ctypes.c_void_p]
        cls.kernel32.FreeLibrary.restype = ctypes.c_int

    @classmethod
    def tearDownClass(cls) -> None:
        module = getattr(cls, "module", None)
        handle = getattr(module, "_handle", 0)
        if handle:
            cls.kernel32.FreeLibrary(handle)
            module._handle = 0

    def get_v1_api(self) -> PluginApi:
        api = PluginApi()
        status = self.get_api(ABI_VERSION, ctypes.byref(api))
        self.assertEqual(status, 0)
        self.assertEqual(api.struct_size, ctypes.sizeof(PluginApi))
        self.assertEqual(api.abi_version, ABI_VERSION)
        self.assertTrue(bool(api.start))
        self.assertTrue(bool(api.update))
        self.assertTrue(bool(api.stop))
        return api

    def test_v1_table_rejects_mismatch_and_cleans_repeated_sessions(self) -> None:
        self.assertEqual(ctypes.sizeof(PluginSnapshot), 32)
        self.assertEqual(ctypes.sizeof(PluginStartInfo), 32)
        self.assertEqual(ctypes.sizeof(PluginApi), 32)

        incompatible = PluginApi()
        self.assertNotEqual(
            self.get_api(ABI_VERSION + 1, ctypes.byref(incompatible)), 0,
            "the real ASI must reject an unsupported plugin ABI",
        )
        assert_no_panel_windows(self)

        api = self.get_v1_api()
        with tempfile.TemporaryDirectory(prefix="glosstrainer-v1-") as raw:
            log_dir = Path(raw)
            bad_info, bad_buffers = make_start_info(
                log_dir, "bad-abi", ABI_VERSION + 1
            )
            bad_context = ctypes.c_void_p()
            bad_status = api.start(
                ctypes.byref(bad_info), ctypes.byref(bad_context)
            )
            if bad_context.value:
                api.stop(bad_context)
            self.assertNotEqual(bad_status, 0)
            self.assertIsNone(bad_context.value)
            assert_no_panel_windows(self)
            self.assertIsNotNone(bad_buffers)

            snapshot = PluginSnapshot(
                1, SNAPSHOT_VALID, 77, 0.0, 12.5, -3.25, 0
            )
            for cycle in range(2):
                info, buffers = make_start_info(
                    log_dir, f"v1-cycle-{cycle}"
                )
                context = ctypes.c_void_p()
                status = api.start(
                    ctypes.byref(info), ctypes.byref(context)
                )
                try:
                    self.assertEqual(status, 0)
                    self.assertIsNotNone(context.value)
                    assert_no_panel_windows(self)
                    api.update(context, ctypes.byref(snapshot))
                    assert_no_panel_windows(self)
                finally:
                    if context.value:
                        api.stop(context)
                    assert_no_panel_windows(self)
                self.assertIsNotNone(buffers)

    def test_optional_trainer_entry_repeatedly_starts_and_stops_cleanly(
        self,
    ) -> None:
        callback_calls: list[tuple[int, int]] = []

        @TrainerCommandFn
        def trainer(command: int, value: int) -> int:
            callback_calls.append((command, value))
            # Never queue an action if the plugin unexpectedly invokes it.
            return -1

        with tempfile.TemporaryDirectory(prefix="glosstrainer-trainer-") as raw:
            log_dir = Path(raw)
            snapshot = PluginSnapshot(
                1, SNAPSHOT_UNAVAILABLE, 0, 0.0, 0.0, 0.0, 0
            )
            for cycle in range(2):
                info, buffers = make_start_info(
                    log_dir, f"trainer-cycle-{cycle}"
                )
                context = ctypes.c_void_p()
                status = self.start_with_trainer(
                    ctypes.byref(info), ctypes.byref(context), trainer
                )
                try:
                    self.assertEqual(status, 0)
                    self.assertIsNotNone(context.value)
                    assert_no_panel_windows(self)
                    api = self.get_v1_api()
                    api.update(context, ctypes.byref(snapshot))
                    assert_no_panel_windows(self)
                    self.assertEqual(
                        callback_calls, [],
                        "the test sends no menu input or trainer command",
                    )
                finally:
                    if context.value:
                        api = self.get_v1_api()
                        api.stop(context)
                    assert_no_panel_windows(self)
                self.assertIsNotNone(buffers)
            self.assertEqual(callback_calls, [])

    def test_optional_overlay_export_stays_silent_while_menu_hidden(
        self,
    ) -> None:
        try:
            render = self.module.shvi_plugin_render_overlay
        except AttributeError:
            self.fail("GlossTrainer.asi is missing shvi_plugin_render_overlay")
        render.argtypes = [
            ctypes.c_void_p,
            ctypes.c_uint32,
            ctypes.c_uint32,
            OverlaySinkFn,
            ctypes.c_void_p,
        ]
        render.restype = None
        self.assertEqual(ctypes.sizeof(OverlayImage), 40)
        self.assertEqual(
            [getattr(OverlayImage, name).offset for name in (
                "x", "y", "width", "height", "stride", "revision", "rgba"
            )],
            [0, 4, 8, 12, 16, 24, 32],
        )

        callback_calls: list[tuple[int, int]] = []

        @TrainerCommandFn
        def trainer(command: int, value: int) -> int:
            callback_calls.append((command, value))
            return -1

        context = ctypes.c_void_p()
        with tempfile.TemporaryDirectory(prefix="glosstrainer-overlay-") as raw:
            info, buffers = make_start_info(Path(raw), "overlay-hidden")
            status = self.start_with_trainer(
                ctypes.byref(info), ctypes.byref(context), trainer
            )
            try:
                self.assertEqual(status, 0)
                self.assertIsNotNone(context.value)
                api = self.get_v1_api()
                snapshot = PluginSnapshot(
                    1, SNAPSHOT_UNAVAILABLE, 0, 0.0, 0.0, 0.0, 0
                )
                api.update(context, ctypes.byref(snapshot))
                assert_no_panel_windows(self)

                def render_once() -> OverlayCapture:
                    return capture_plugin_overlay(render, context)

                assert_overlay_hidden(self, render_once, duration=0.15)
                self.assertEqual(callback_calls, [])
                assert_no_panel_windows(self)
            finally:
                if context.value:
                    self.get_v1_api().stop(context)
                assert_no_panel_windows(self)
            self.assertIsNotNone(buffers)

class GlossTrainerRuntimeLoaderTests(unittest.TestCase):
    """Exercise the legacy and trainer-aware directory loader with a real ASI."""

    @classmethod
    def setUpClass(cls) -> None:
        require_windows_x64()
        cls.asi_path = CONFIG["asi"]
        cls.runtime_path = CONFIG["runtime"]
        if cls.asi_path is None or not cls.asi_path.is_file():
            raise FileNotFoundError(
                f"GlossTrainer ASI not found: {cls.asi_path}"
            )
        if cls.runtime_path is None or not cls.runtime_path.is_file():
            raise FileNotFoundError(
                f"GlossHookVI runtime DLL not found: {cls.runtime_path}"
            )

    def setUp(self) -> None:
        self.temporary = tempfile.TemporaryDirectory(
            prefix="glosstrainer-loader-"
        )
        self.root = Path(self.temporary.name)
        self.runtime_dir = self.root / "runtime"
        self.plugins_dir = self.root / "plugins"
        self.log_dir = self.root / "logs"
        self.runtime_dir.mkdir()
        self.plugins_dir.mkdir()
        self.log_dir.mkdir()

        self.runtime_copy = self.runtime_dir / self.runtime_path.name
        shutil.copy2(self.runtime_path, self.runtime_copy)
        manifest_source = self.runtime_path.with_name("supported_builds.tsv")
        if not manifest_source.is_file():
            self.temporary.cleanup()
            self.fail(f"runtime manifest not found: {manifest_source}")
        manifest_bytes = manifest_source.read_bytes()

        # This inert byte string is used only to exercise manifest lookup;
        # neither the runtime nor the test starts it as a process.
        self.game_identity = self.root / "synthetic-game-identity.exe"
        self.game_identity.write_bytes(
            b"GlossTrainer QA identity only; never execute\n"
        )
        digest = hashlib.sha256(self.game_identity.read_bytes()).hexdigest()
        if manifest_bytes and not manifest_bytes.endswith((b"\n", b"\r")):
            manifest_bytes += b"\n"
        (self.runtime_dir / manifest_source.name).write_bytes(
            manifest_bytes + f"{digest}\tqa.synthetic\n".encode("ascii")
        )
        self.asi_copy = self.plugins_dir / "GlossTrainer.asi"
        shutil.copy2(self.asi_path, self.asi_copy)

        self.runtime = ctypes.CDLL(str(self.runtime_copy), use_last_error=True)
        self.open_directory = self.runtime.shvi_open_directory
        self.open_directory.argtypes = [
            ctypes.c_uint32,
            ctypes.c_wchar_p,
            ctypes.c_wchar_p,
            ctypes.c_wchar_p,
            HudCallback,
            PluginReportCallback,
        ]
        self.open_directory.restype = ctypes.c_int32
        self.open_directory_with_trainer = (
            self.runtime.shvi_open_directory_with_trainer
        )
        self.open_directory_with_trainer.argtypes = [
            ctypes.c_uint32,
            ctypes.c_wchar_p,
            ctypes.c_wchar_p,
            ctypes.c_wchar_p,
            HudCallback,
            PluginReportCallback,
            TrainerCommandFn,
        ]
        self.open_directory_with_trainer.restype = ctypes.c_int32
        self.update = self.runtime.shvi_update
        self.update.argtypes = [
            ctypes.c_uint64,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_float,
            ctypes.c_float,
            ctypes.c_float,
        ]
        self.update.restype = None
        self.close = self.runtime.shvi_close
        self.close.argtypes = []
        self.close.restype = None

        self.kernel32 = ctypes.WinDLL("kernel32", use_last_error=True)
        self.kernel32.FreeLibrary.argtypes = [ctypes.c_void_p]
        self.kernel32.FreeLibrary.restype = ctypes.c_int
        self.kernel32.GetModuleHandleW.argtypes = [ctypes.c_wchar_p]
        self.kernel32.GetModuleHandleW.restype = ctypes.c_void_p
        self.session_open = False

    def tearDown(self) -> None:
        try:
            if getattr(self, "session_open", False):
                self.close()
                self.session_open = False
                assert_no_panel_windows(self)
        finally:
            module = getattr(self, "runtime", None)
            handle = getattr(module, "_handle", 0)
            if handle:
                self.kernel32.FreeLibrary(handle)
                module._handle = 0
            self.temporary.cleanup()

    def _report_callback(
        self, reports: list[tuple[str, int]]
    ) -> PluginReportCallback:
        @PluginReportCallback
        def report(name: str, status: int) -> None:
            reports.append((name, status))

        return report

    def _assert_plugin_reported(
        self, reports: list[tuple[str, int]]
    ) -> None:
        self.assertEqual(reports, [("GlossTrainer.asi", OPEN_OK)])

    def _open_arguments(self) -> tuple[str, str, str]:
        return (
            str(self.game_identity),
            str(self.plugins_dir),
            str(self.log_dir),
        )

    def test_legacy_directory_loader_keeps_v1_plugin_compatible(self) -> None:
        assert_no_panel_windows(self)
        reports: list[tuple[str, int]] = []
        report = self._report_callback(reports)
        game, plugins, logs = self._open_arguments()

        self.assertEqual(
            self.open_directory(
                ABI_VERSION + 1,
                game,
                plugins,
                logs,
                null_callback(HudCallback),
                report,
            ),
            OPEN_ABI_MISMATCH,
        )
        self.assertEqual(reports, [])
        assert_no_panel_windows(self)

        status = self.open_directory(
            ABI_VERSION,
            game,
            plugins,
            logs,
            null_callback(HudCallback),
            report,
        )
        self.session_open = status == OPEN_OK
        try:
            self.assertEqual(status, OPEN_OK)
            self._assert_plugin_reported(reports)
            assert_no_panel_windows(self)
            self.update(10, SNAPSHOT_UNAVAILABLE, 0, 0.0, 0.0, 0.0)
        finally:
            if self.session_open:
                self.close()
                self.session_open = False
            assert_no_panel_windows(self)

    def test_trainer_directory_loader_selects_optional_entry_and_cleans_up(
        self,
    ) -> None:
        assert_no_panel_windows(self)
        reports: list[tuple[str, int]] = []
        report = self._report_callback(reports)
        command_calls: list[tuple[int, int]] = []

        @TrainerCommandFn
        def trainer(command: int, value: int) -> int:
            command_calls.append((command, value))
            # Refuse every command; this test intentionally invokes none.
            return -1

        game, plugins, logs = self._open_arguments()
        self.assertEqual(
            self.open_directory_with_trainer(
                ABI_VERSION + 1,
                game,
                plugins,
                logs,
                null_callback(HudCallback),
                report,
                trainer,
            ),
            OPEN_ABI_MISMATCH,
        )
        self.assertEqual(reports, [])
        self.assertEqual(command_calls, [])
        assert_no_panel_windows(self)

        snapshot = (10, SNAPSHOT_UNAVAILABLE, 0, 0.0, 0.0, 0.0)
        for cycle in range(2):
            reports.clear()
            status = self.open_directory_with_trainer(
                ABI_VERSION,
                game,
                plugins,
                logs,
                null_callback(HudCallback),
                report,
                trainer,
            )
            self.session_open = status == OPEN_OK
            try:
                self.assertEqual(status, OPEN_OK)
                self._assert_plugin_reported(reports)
                assert_no_panel_windows(self)
                self.update(*snapshot)
                assert_no_panel_windows(self)
                self.assertEqual(
                    command_calls, [],
                    "the test sends no WM_KEYDOWN or trainer command",
                )
            finally:
                if self.session_open:
                    self.close()
                    self.session_open = False
                assert_no_panel_windows(self)

        self.assertEqual(command_calls, [])

    def test_host_render_overlay_skips_sink_while_menu_hidden(self) -> None:
        try:
            render = self.runtime.shvi_render_overlay
        except AttributeError:
            self.fail("GlossHookVI.dll is missing shvi_render_overlay")
        render.argtypes = [
            ctypes.c_uint32,
            ctypes.c_uint32,
            OverlaySinkFn,
            ctypes.c_void_p,
        ]
        render.restype = None

        reports: list[tuple[str, int]] = []
        report = self._report_callback(reports)
        command_calls: list[tuple[int, int]] = []

        @TrainerCommandFn
        def trainer(command: int, value: int) -> int:
            command_calls.append((command, value))
            return -1

        game, plugins, logs = self._open_arguments()
        status = self.open_directory_with_trainer(
            ABI_VERSION,
            game,
            plugins,
            logs,
            null_callback(HudCallback),
            report,
            trainer,
        )
        self.session_open = status == OPEN_OK
        try:
            self.assertEqual(status, OPEN_OK)
            self._assert_plugin_reported(reports)
            self.update(10, SNAPSHOT_UNAVAILABLE, 0, 0.0, 0.0, 0.0)
            assert_no_panel_windows(self)

            def render_once() -> OverlayCapture:
                return capture_runtime_overlay(render)

            assert_overlay_hidden(self, render_once, duration=0.15)
            self.assertEqual(command_calls, [])
            assert_no_panel_windows(self)
        finally:
            if self.session_open:
                self.close()
                self.session_open = False
            assert_no_panel_windows(self)


def parse_args(argv: list[str]) -> tuple[argparse.Namespace, list[str]]:
    parser = argparse.ArgumentParser(description=__doc__)
    runtime_dir = PROJECT_ROOT / "build" / "release" / "runtime"
    parser.add_argument(
        "--asi",
        type=Path,
        default=runtime_dir / "plugins" / "GlossTrainer.asi",
        help="real x64 GlossTrainer ASI (default: %(default)s)",
    )
    parser.add_argument(
        "--runtime",
        type=Path,
        default=runtime_dir / "GlossHookVI.dll",
        help="GlossHookVI runtime DLL (default: %(default)s)",
    )
    return parser.parse_known_args(argv)


if __name__ == "__main__":
    options, unittest_args = parse_args(sys.argv[1:])
    CONFIG.update(asi=options.asi, runtime=options.runtime)
    unittest.main(argv=[sys.argv[0], *unittest_args])
