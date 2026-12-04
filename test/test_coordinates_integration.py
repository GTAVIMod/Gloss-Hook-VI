"""Black-box Windows integration checks for the Coordinates runtime ABI.

PowerShell examples from the project root using the xmake release artifacts:
    py -3 test/test_coordinates_integration.py -v
    py -3 test/test_coordinates_integration.py -v --game "E:/Games/GTA6/GTA6.Xbox.v1.0.2.1/game_scarlett_master.exe"

The optional game executable is only passed to shvi_open as an identity input;
this test suite never starts it. All coordinate samples are synthetic ABI calls.
"""

from __future__ import annotations

import argparse
import ctypes
import hashlib
import json
import math
import os
from pathlib import Path
import sys
import tempfile
import time
import unittest


ABI_VERSION = 1
VALID = 0
NO_PLAYER = 1
UNAVAILABLE = 2
OPEN_OK = 0
OPEN_INVALID_ARGUMENT = -1
OPEN_ABI_MISMATCH = -2
OPEN_PLUGIN_LOAD_FAILED = -7
OPEN_UNSUPPORTED_BUILD = -5


class HudSample(ctypes.Structure):
    _fields_ = [
        ("state", ctypes.c_int32),
        ("x", ctypes.c_float),
        ("y", ctypes.c_float),
        ("z", ctypes.c_float),
    ]


# The runtime's HUD sink is a synchronous __cdecl callback.
CoordinatesHudSink = ctypes.CFUNCTYPE(None, ctypes.POINTER(HudSample))

PROJECT_ROOT = Path(__file__).resolve().parents[1]
MANIFEST_PATH = PROJECT_ROOT / "runtime" / "supported_builds.tsv"
CONFIG: dict[str, Path | None] = {"dll": None, "asi": None, "game": None}


def _load_manifest(path: Path) -> dict[str, str]:
    """Read the runtime's SHA-256<TAB>build-ID manifest and reject ambiguity."""
    manifest: dict[str, str] = {}
    with path.open("r", encoding="utf-8") as stream:
        for line_number, line in enumerate(stream, start=1):
            if not line.strip() or line.lstrip().startswith("#"):
                continue
            fields = line.rstrip("\r\n").split("\t")
            if len(fields) != 2:
                raise AssertionError(f"bad manifest row at {path}:{line_number}")
            digest, build = fields
            if len(digest) != 64 or any(ch not in "0123456789abcdefABCDEF" for ch in digest):
                raise AssertionError(f"manifest SHA-256 is malformed at {path}:{line_number}")
            if (not build or any(ch not in "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789._-"
                                 for ch in build) or digest.lower() in manifest):
                raise AssertionError(f"empty build or duplicate fingerprint at {path}:{line_number}")
            manifest[digest.lower()] = build
    if not manifest:
        raise AssertionError(f"manifest contains no supported builds: {path}")
    return manifest


def _sha256_file(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def _bind(runtime: ctypes.CDLL, name: str, argtypes: list[object], restype: object):
    function = getattr(runtime, name)
    function.argtypes = argtypes
    function.restype = restype
    return function


def _read_jsonl(log_dir: Path) -> list[dict[str, object]]:
    records: list[dict[str, object]] = []
    for path in sorted(log_dir.glob("*.jsonl"), key=lambda item: item.name.casefold()):
        with path.open("r", encoding="utf-8") as stream:
            for line_number, line in enumerate(stream, start=1):
                if not line.strip():
                    raise AssertionError(f"blank JSONL record: {path.name}:{line_number}")
                try:
                    record = json.loads(line)
                except json.JSONDecodeError as exc:
                    raise AssertionError(
                        f"invalid JSONL record at {path.name}:{line_number}: {exc}"
                    ) from exc
                if not isinstance(record, dict):
                    raise AssertionError(f"JSONL record is not an object: {path.name}:{line_number}")
                records.append(record)
    return records


def _group_by_session(records: list[dict[str, object]]) -> dict[str, list[dict[str, object]]]:
    sessions: dict[str, list[dict[str, object]]] = {}
    for record in records:
        session = record.get("session")
        if not isinstance(session, str) or not session:
            raise AssertionError(f"record has missing/empty session: {record!r}")
        sessions.setdefault(session, []).append(record)
    return sessions


def _assert_record_contract(test: unittest.TestCase, record: dict[str, object]) -> None:
    event = record.get("event")
    test.assertIn(event, {"start", "sample", "stop"}, record)
    test.assertIsInstance(record.get("build"), str)
    test.assertTrue(record["build"], record)
    time_ms = record.get("time_ms")
    test.assertIsInstance(time_ms, int)
    test.assertGreaterEqual(time_ms, 0)

    common = {"event", "session", "build", "time_ms"}
    test.assertTrue(common.issubset(record), record)
    if event == "start" or event == "stop":
        test.assertEqual(set(record), common, record)
    else:
        sample_base = common | {"update", "status"}
        test.assertEqual(event, "sample")
        test.assertTrue(sample_base.issubset(record), record)
        test.assertIsInstance(record["update"], int)
        test.assertIn(record["status"], {"ok", "no_player", "unavailable"}, record)
        status = record["status"]
        if status == "ok":
            test.assertIsInstance(record["ped"], int)
            test.assertTrue({"x", "y", "z"}.issubset(record), record)
            for axis in ("x", "y", "z"):
                test.assertIsInstance(record[axis], (int, float))
                test.assertTrue(math.isfinite(float(record[axis])), record)
            test.assertEqual(set(record), sample_base | {"ped", "x", "y", "z"}, record)
        else:
            test.assertFalse("ped" in record, record)
            test.assertFalse({"x", "y", "z"}.intersection(record), record)
            test.assertEqual(set(record), sample_base, record)


class CoordinatesIntegrationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        if os.name != "nt" or ctypes.sizeof(ctypes.c_void_p) != 8:
            raise unittest.SkipTest("Coordinates integration ABI requires 64-bit Windows")
        dll = CONFIG["dll"]
        asi = CONFIG["asi"]
        game = CONFIG["game"]
        if dll is None or asi is None:
            raise unittest.SkipTest("supply --dll and --asi to run binary integration checks")
        if not dll.is_file():
            raise FileNotFoundError(f"runtime DLL does not exist: {dll}")
        if not asi.is_file():
            raise FileNotFoundError(f"Coordinates ASI does not exist: {asi}")
        if game is not None and not game.is_file():
            raise FileNotFoundError(f"game executable does not exist: {game}")

        cls.dll_path = dll.resolve(strict=True)
        cls.asi_path = asi.resolve(strict=True)
        cls.game_path = game.resolve(strict=True) if game is not None else None
        cls.manifest = _load_manifest(MANIFEST_PATH)
        # Loading the runtime is the only DLL operation. `game_path` is never
        # passed to CreateProcess, subprocess, ShellExecute, or an equivalent.
        cls.runtime = ctypes.CDLL(str(cls.dll_path))
        cls.open_runtime = _bind(
            cls.runtime,
            "shvi_open",
            [ctypes.c_uint32, ctypes.c_wchar_p, ctypes.c_wchar_p, ctypes.c_wchar_p],
            ctypes.c_int32,
        )
        cls.update_runtime = _bind(
            cls.runtime,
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
        cls.close_runtime = _bind(cls.runtime, "shvi_close", [], None)

    def _open(
        self,
        log_dir: Path,
        *,
        abi: int = ABI_VERSION,
        asi: Path | None = None,
        game: Path | None = None,
    ) -> int:
        game_path = self.game_path if game is None else game
        return self.open_runtime(
            abi,
            str(game_path) if game_path is not None else None,
            str(asi or self.asi_path),
            str(log_dir),
        )

    def test_lifecycle_ordering_clear_reopen_and_log_fingerprint(self) -> None:
        with tempfile.TemporaryDirectory(prefix="shvi-coordinates-qa-") as temporary:
            root = Path(temporary)
            rejected_logs = root / "rejected"
            rejected_logs.mkdir()

            # With no game path there is no fingerprint to verify. Keep the
            # CLI optional for this argument, while requiring a known build for
            # the lifecycle run below.
            if self.game_path is None:
                self.assertEqual(self._open(rejected_logs), OPEN_INVALID_ARGUMENT)
                self.assertEqual(_read_jsonl(rejected_logs), [])
                self.skipTest("pass --game with an executable listed in the build manifest")

            # ABI mismatch is rejected before a session is created or logged.
            self.assertEqual(
                self._open(rejected_logs, abi=ABI_VERSION + 1), OPEN_ABI_MISMATCH
            )
            self.assertEqual(_read_jsonl(rejected_logs), [])

            game_digest = _sha256_file(self.game_path)
            self.assertIn(
                game_digest,
                self.manifest,
                f"--game SHA-256 {game_digest} is absent from {MANIFEST_PATH}",
            )
            expected_build = self.manifest[game_digest]

            # An unlisted executable must fail fingerprint verification without
            # creating a session. This tiny fixture is never launched.
            mismatch_game = root / "unrecognized-game.exe"
            mismatch_game.write_bytes(b"SHVI QA unsupported executable fixture\n")
            self.assertEqual(
                self._open(rejected_logs, game=mismatch_game), OPEN_UNSUPPORTED_BUILD
            )
            self.assertEqual(_read_jsonl(rejected_logs), [])

            # A malformed test-only ASI exercises the plugin-load failure path;
            # it is isolated in the temp directory and never overwrites input.
            mismatch_asi = root / "mismatched-plugin.asi"
            mismatch_asi.write_bytes(b"SHVI QA incompatible plugin fixture\n")
            self.assertEqual(
                self._open(rejected_logs, asi=mismatch_asi), OPEN_PLUGIN_LOAD_FAILED
            )
            self.assertEqual(_read_jsonl(rejected_logs), [])

            log_dir = root / "logs"
            log_dir.mkdir()
            self.assertEqual(self._open(log_dir), OPEN_OK)
            self.addCleanup(self.close_runtime)

            # A real origin sample remains valid; validity must not be inferred
            # from nonzero coordinates. Every update below is synthetic.
            self.update_runtime(1, VALID, 77, 0.0, 0.0, 0.0)
            # Same-status updates are rate-limited until the sample interval.
            self.update_runtime(2, VALID, 77, 12.5, -3.25, 0.0)
            time.sleep(0.22)
            self.update_runtime(3, VALID, 77, 12.5, -3.25, 0.0)
            # Both absent-player and unavailable updates clear coordinate fields.
            self.update_runtime(4, NO_PLAYER, 0, 0.0, 0.0, 0.0)
            self.update_runtime(5, UNAVAILABLE, 0, 999.0, 999.0, 999.0)
            # Duplicate and out-of-order sequence numbers must not replace the
            # last accepted state or produce additional samples.
            self.update_runtime(5, VALID, 88, 1.0, 2.0, 3.0)
            self.update_runtime(4, VALID, 88, 4.0, 5.0, 6.0)
            self.update_runtime(6, VALID, 77, -1.0, 0.0, 42.0)

            self.close_runtime()
            first_close_records = _read_jsonl(log_dir)
            first_sessions = _group_by_session(first_close_records)
            self.assertEqual(len(first_sessions), 1, first_close_records)
            first_session = next(iter(first_sessions.values()))
            for record in first_session:
                _assert_record_contract(self, record)
            self.assertEqual([row["event"] for row in first_session],
                             ["start", "sample", "sample", "sample", "sample", "sample", "stop"])
            samples = [row for row in first_session if row["event"] == "sample"]
            self.assertEqual([row["update"] for row in samples], [1, 3, 4, 5, 6])
            self.assertEqual([row["status"] for row in samples],
                             ["ok", "ok", "no_player", "unavailable", "ok"])
            self.assertEqual(
                [(samples[0][axis]) for axis in ("x", "y", "z")],
                [0, 0, 0],
                "the world origin is a valid coordinate sample",
            )
            self.assertEqual([samples[1][axis] for axis in ("x", "y", "z")],
                             [12.5, -3.25, 0])
            self.assertEqual([samples[-1][axis] for axis in ("x", "y", "z")],
                             [-1.0, 0.0, 42.0])

            # Per-session build/fingerprint metadata must remain consistent.
            builds = {record["build"] for record in first_session}
            self.assertEqual(builds, {expected_build}, first_session)

            # Close is idempotent, and late updates after shutdown are ignored.
            for sequence in range(6, 70):
                self.update_runtime(sequence, VALID, 77, float(sequence), 0.0, 0.0)
                self.close_runtime()
            self.assertEqual(_read_jsonl(log_dir), first_close_records)

            # Reopen creates a new session and starts its sequence afresh.
            self.assertEqual(self._open(log_dir), OPEN_OK)
            self.addCleanup(self.close_runtime)
            self.update_runtime(1, VALID, 5, 0.0, 0.0, 0.0)
            self.close_runtime()
            all_records = _read_jsonl(log_dir)
            sessions = _group_by_session(all_records)
            self.assertEqual(len(sessions), 2, all_records)
            self.assertNotEqual(*sessions.keys())
            for records in sessions.values():
                for record in records:
                    _assert_record_contract(self, record)
                self.assertEqual(records[0]["event"], "start")
                self.assertEqual(records[-1]["event"], "stop")
                self.assertEqual(sum(row["event"] == "stop" for row in records), 1)
                self.assertEqual({row["build"] for row in records}, {expected_build})

            reopened = [rows for rows in sessions.values()
                        if [row.get("update") for row in rows if row["event"] == "sample"] == [1]
                        and rows[0]["session"] != first_session[0]["session"]]
            self.assertEqual(len(reopened), 1, all_records)
            reopened_samples = [row for row in reopened[0] if row["event"] == "sample"]
            self.assertEqual(reopened_samples[0]["status"], "ok")
            self.assertEqual([reopened_samples[0][axis] for axis in ("x", "y", "z")], [0, 0, 0])

    def test_coordinates_hud_sink_throttles_clears_and_reopens(self) -> None:
        if self.game_path is None:
            self.skipTest("pass --game with an executable listed in the build manifest")

        game_digest = _sha256_file(self.game_path)
        self.assertIn(
            game_digest,
            self.manifest,
            f"--game SHA-256 {game_digest} is absent from {MANIFEST_PATH}",
        )

        open_with_hud = _bind(
            self.runtime,
            "shvi_open_with_coordinates_hud",
            [
                ctypes.c_uint32,
                ctypes.c_wchar_p,
                ctypes.c_wchar_p,
                ctypes.c_wchar_p,
                CoordinatesHudSink,
            ],
            ctypes.c_int32,
        )
        events: list[tuple[int, float, float, float] | None] = []

        def receive_hud_sample(sample: ctypes.POINTER(HudSample)) -> None:
            if not sample:
                events.append(None)
                return
            value = sample.contents
            events.append((value.state, value.x, value.y, value.z))

        # Keep both Python callback references alive until the finally block
        # has closed whichever session is active.
        callback = receive_hud_sample
        sink = CoordinatesHudSink(callback)

        with tempfile.TemporaryDirectory(prefix="shvi-coordinates-hud-qa-") as temporary:
            log_dir = Path(temporary) / "logs"
            log_dir.mkdir()
            session_open = False
            try:
                result = open_with_hud(
                    ABI_VERSION,
                    str(self.game_path),
                    str(self.asi_path),
                    str(log_dir),
                    sink,
                )
                self.assertEqual(result, OPEN_OK)
                session_open = True

                # Reports happen inside shvi_update: finite world origin is
                # valid, and a same-state update is throttled for 200 ms.
                self.update_runtime(1, VALID, 77, 0.0, 0.0, 0.0)
                self.assertEqual(events, [(VALID, 0.0, 0.0, 0.0)])
                self.update_runtime(2, VALID, 77, 99.0, 98.0, 97.0)
                self.assertEqual(events, [(VALID, 0.0, 0.0, 0.0)])

                # An out-of-order update cannot replace the active value.
                self.update_runtime(1, VALID, 77, 91.0, 92.0, 93.0)
                self.assertEqual(events, [(VALID, 0.0, 0.0, 0.0)])

                time.sleep(0.22)
                self.update_runtime(3, VALID, 77, 12.5, -3.25, 0.0)
                self.assertEqual(events[-1], (VALID, 12.5, -3.25, 0.0))

                # Non-finite valid input becomes unavailable and synchronously
                # clears the old coordinates with zeroed fields.
                previous_count = len(events)
                self.update_runtime(4, VALID, 77, math.nan, 7.0, math.inf)
                self.assertEqual(len(events), previous_count + 1)
                self.assertEqual(events[-1], (UNAVAILABLE, 0.0, 0.0, 0.0))

                # State transitions are reported immediately, including the
                # distinction between no player and unavailable.
                previous_count = len(events)
                self.update_runtime(5, NO_PLAYER, 0, 0.0, 0.0, 0.0)
                self.assertEqual(len(events), previous_count + 1)
                self.assertEqual(events[-1], (NO_PLAYER, 0.0, 0.0, 0.0))
                previous_count = len(events)
                self.update_runtime(6, UNAVAILABLE, 0, 999.0, 999.0, 999.0)
                self.assertEqual(len(events), previous_count + 1)
                self.assertEqual(events[-1], (UNAVAILABLE, 0.0, 0.0, 0.0))

                # A stale valid update cannot revive cleared coordinates; a
                # newer finite sample recovers on the state transition.
                previous_count = len(events)
                self.update_runtime(5, VALID, 77, 1.0, 2.0, 3.0)
                self.assertEqual(len(events), previous_count)
                self.update_runtime(7, VALID, 77, -1.0, 2.0, 8.0)
                self.assertEqual(events[-1], (VALID, -1.0, 2.0, 8.0))

                self.close_runtime()
                session_open = False
                self.assertIsNone(events[-1], "closing the session must clear the HUD sink")

                # No updates or repeated closes may call the sink after close.
                after_close = events.copy()
                self.update_runtime(8, VALID, 77, 4.0, 5.0, 6.0)
                self.close_runtime()
                self.assertEqual(events, after_close)

                # A reopened session accepts sequence 1 and reports its own
                # first value without replaying the previous session's sample.
                result = open_with_hud(
                    ABI_VERSION,
                    str(self.game_path),
                    str(self.asi_path),
                    str(log_dir),
                    sink,
                )
                self.assertEqual(result, OPEN_OK)
                session_open = True
                self.assertIsNone(events[-1])
                previous_count = len(events)
                self.update_runtime(1, VALID, 5, -4.0, 5.0, 6.0)
                self.assertEqual(len(events), previous_count + 1)
                self.assertEqual(events[-1], (VALID, -4.0, 5.0, 6.0))

                self.close_runtime()
                session_open = False
                self.assertIsNone(events[-1])
                after_reopened_close = events.copy()
                self.update_runtime(2, VALID, 5, 40.0, 50.0, 60.0)
                self.assertEqual(events, after_reopened_close)
            finally:
                # The callback stays strongly referenced through close even if
                # an assertion or runtime call above raises.
                if session_open:
                    self.close_runtime()


def _parse_args(argv: list[str]) -> tuple[argparse.Namespace, list[str]]:
    parser = argparse.ArgumentParser(description=__doc__)
    runtime_dir = PROJECT_ROOT / "build" / "release" / "runtime"
    parser.add_argument(
        "--dll", type=Path, default=runtime_dir / "GlossHookVI.dll",
        help="runtime DLL exporting shvi_open/update/close (default: %(default)s)",
    )
    parser.add_argument(
        "--asi", type=Path, default=runtime_dir / "plugins" / "Coordinates.asi",
        help="Coordinates.asi plugin path (default: %(default)s)",
    )
    parser.add_argument("--game", type=Path, help="optional known game EXE; it is never launched")
    return parser.parse_known_args(argv)


if __name__ == "__main__":
    options, unittest_args = _parse_args(sys.argv[1:])
    CONFIG.update(dll=options.dll, asi=options.asi, game=options.game)
    unittest.main(argv=[sys.argv[0], *unittest_args])
