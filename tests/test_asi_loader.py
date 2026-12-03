"""Black-box integration checks for the Windows x64 ASI loader."""
import ctypes as C
from datetime import datetime, timedelta
import os
from pathlib import Path
import re
import shutil
import sys
import tempfile
import unittest

TOOLS = Path(__file__).resolve().parents[1] / "tools"
sys.path.insert(0, str(TOOLS))
from package_host import (  # noqa: E402
    ABI_VERSION, DISPATCH, HostAPI, PRESENT_TOKEN, PTR, SCRIPT_ARCHIVE_SIZE,
    U64, bind, check,
)

NOT_FOUND = -4
BIN_DIR = None
LOG_PREFIX = "2026-12-03T00:00:00Z event=seed file=sentinel.asi\n"
LOG_LINE_PATTERN = re.compile(
    r"^\[(?P<timestamp>\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2})\] "
    r"(?P<message>.+)$"
)
LOAD_LINE_PATTERN = re.compile(
    r"^加载 (?P<filename>.+) \[(?P<result>成功|失败)\]$"
)
UNLOAD_LINE_PATTERN = re.compile(r"^卸载 (?P<filename>.+) \[成功\]$")


def read_log(path, historical_prefix=""):
    """Parse new local-time message lines, leaving seeded history as raw text."""
    contents = path.read_text(encoding="utf-8")
    appended = contents
    if historical_prefix:
        if not contents.startswith(historical_prefix):
            raise AssertionError("asi.log history was replaced or changed")
        appended = contents[len(historical_prefix):]

    events = []
    for line in appended.splitlines():
        match = LOG_LINE_PATTERN.fullmatch(line)
        if not match:
            raise AssertionError(f"malformed ASI log line: {line!r}")
        try:
            timestamp = datetime.strptime(match.group("timestamp"), "%Y-%m-%d %H:%M:%S")
        except ValueError as exc:
            raise AssertionError(
                f"ASI log timestamp is not local second precision: {line!r}"
            ) from exc
        events.append({"timestamp": timestamp, "message": match.group("message")})
    return contents, events


class AsiLoaderIntegration(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        if os.name != "nt" or C.sizeof(C.c_void_p) != 8:
            raise unittest.SkipTest("ASI loader integration requires Windows x64 Python")
        if BIN_DIR is None:
            raise RuntimeError("pass the build binary directory as argv[1]")

        cls.bin_dir = Path(BIN_DIR).resolve(strict=True)
        cls.runtime_path = cls.bin_dir / "ScriptHookVI.dll"
        cls.counter_path = cls.bin_dir / "shvi_counter.asi"
        if not cls.runtime_path.is_file() or not cls.counter_path.is_file():
            raise FileNotFoundError(
                f"expected ScriptHookVI.dll and shvi_counter.asi in {cls.bin_dir}"
            )

        # The copied ASIs import the runtime by name. Keep the build directory in
        # the DLL search path while loading those copies from temporary folders.
        cls.dll_directory = os.add_dll_directory(str(cls.bin_dir))
        cls.runtime = C.CDLL(str(cls.runtime_path))
        cls.context_create = bind(
            cls.runtime, "shvi_context_create", C.POINTER(HostAPI), C.POINTER(PTR)
        )
        cls.context_tick = bind(cls.runtime, "shvi_context_tick", PTR)
        cls.context_destroy = bind(cls.runtime, "shvi_context_destroy", PTR)
        cls.asi_open = bind(cls.runtime, "shvi_asi_open", PTR, C.c_wchar_p)
        cls.asi_load = bind(
            cls.runtime, "shvi_asi_load", PTR, C.c_wchar_p, C.POINTER(PTR), C.POINTER(PTR)
        )
        cls.asi_scan = bind(
            cls.runtime, "shvi_asi_scan", PTR,
            C.POINTER(C.c_uint32), C.POINTER(C.c_uint32),
        )
        cls.asi_close = bind(cls.runtime, "shvi_asi_close", PTR)

        cls.get_proc_address = C.WinDLL("kernel32", use_last_error=True).GetProcAddress
        cls.get_proc_address.argtypes = [PTR, C.c_char_p]
        cls.get_proc_address.restype = PTR

    @classmethod
    def tearDownClass(cls):
        handle = getattr(cls, "dll_directory", None)
        if handle is not None:
            handle.close()

    def make_session(self, directory):
        session = {
            "context": PTR(),
            "opened": False,
            "dispatch_calls": 0,
            "archive_size": 987654321,
            "token": 73,
        }

        @DISPATCH
        def dispatch(_user, operation, _arguments, count, result):
            if count != 0 or not result:
                return -1
            if operation == SCRIPT_ARCHIVE_SIZE:
                session["dispatch_calls"] += 1
                result[0] = session["archive_size"]
                return 0
            if operation == PRESENT_TOKEN:
                session["dispatch_calls"] += 1
                result[0] = session["token"]
                return 0
            return NOT_FOUND

        api = HostAPI(C.sizeof(HostAPI), ABI_VERSION, dispatch, None)
        session["dispatch"] = dispatch
        session["api"] = api
        check(self.context_create(C.byref(api), C.byref(session["context"])), "create context")
        self.addCleanup(self.destroy_session, session)
        check(self.asi_open(session["context"], str(directory)), "open ASI directory")
        session["opened"] = True
        self.addCleanup(self.close_session, session)
        return session

    def close_session(self, session):
        # Keep the handle live if close fails; callers can retry cleanup.
        if session["opened"] and session["context"]:
            check(self.asi_close(session["context"]), "close ASI directory")
            session["opened"] = False

    def destroy_session(self, session):
        if session["context"]:
            check(self.context_destroy(session["context"]), "destroy context")
            session["context"] = PTR()
            # context_destroy owns implicit ASI cleanup.
            session["opened"] = False

    def temp_directory(self):
        temporary = tempfile.TemporaryDirectory(prefix="shvi-asi-")
        self.addCleanup(temporary.cleanup)
        directory = Path(temporary.name) / "插件目录-测试"
        directory.mkdir()
        return directory

    def copy_counter(self, directory, filename):
        target = directory / filename
        shutil.copy2(self.counter_path, target)
        return target

    def scan(self, session):
        loaded, failed = C.c_uint32(), C.c_uint32()
        check(self.asi_scan(session["context"], C.byref(loaded), C.byref(failed)), "scan ASIs")
        return loaded.value, failed.value

    def assert_log_contract(self, events):
        index = 0
        while index < len(events):
            event = events[index]
            message = event["message"]
            load_match = LOAD_LINE_PATTERN.fullmatch(message)
            if load_match and load_match.group("result") == "失败":
                self.assertLess(index + 1, len(events), "failed load omitted its reason line")
                reason = events[index + 1]
                self.assertEqual(
                    reason["timestamp"], event["timestamp"],
                    "failure reason must immediately follow its load line with the same timestamp",
                )
                self.assertRegex(reason["message"], r"^失败原因：[\u3400-\u9fff]")
                self.assertRegex(reason["message"], r"SDK 状态 -?\d+")
                index += 2
                continue

            if (
                message in ("ASI 加载器已启动", "ASI 加载器已关闭")
                or (load_match and load_match.group("result") == "成功")
                or UNLOAD_LINE_PATTERN.fullmatch(message)
            ):
                index += 1
                continue
            self.fail(f"unexpected ASI log message or detached failure reason: {message!r}")

    def assert_failure_diagnostic(self, events, filename, expected_reason):
        matches = []
        for index, event in enumerate(events):
            load_match = LOAD_LINE_PATTERN.fullmatch(event["message"])
            if (
                load_match
                and load_match.group("result") == "失败"
                and load_match.group("filename") == filename
            ):
                matches.append(index)

        self.assertTrue(matches, f"no failed-load line for {filename!r}")
        for index in matches:
            self.assertEqual(
                events[index + 1]["message"], expected_reason,
                f"unexpected failure diagnostic for {filename!r}",
            )
            self.assertEqual(
                events[index + 1]["timestamp"], events[index]["timestamp"],
                "failure reason timestamp differs from its load line",
            )

    def assert_local_log_times(self, events, started_at, finished_at):
        earliest = started_at - timedelta(seconds=1)
        latest = finished_at + timedelta(seconds=1)
        for event in events:
            self.assertGreaterEqual(event["timestamp"], earliest)
            self.assertLessEqual(
                event["timestamp"], latest,
                "log timestamp does not match the machine's local time",
            )

    def counter_read(self, module, state):
        address = self.get_proc_address(module, b"shvi_counter_read")
        self.assertTrue(address, "loaded counter ASI omitted shvi_counter_read")
        read = C.CFUNCTYPE(C.c_int32, PTR, C.POINTER(U64), C.POINTER(U64))(address)
        queries, archive_size = U64(), U64()
        check(read(state, C.byref(queries), C.byref(archive_size)), "read counter state")
        return queries.value, archive_size.value

    def test_scan_loads_only_top_level_mixed_case_as_is_and_logs_failures(self):
        directory = self.temp_directory()
        # The two valid plugins use mixed-case extensions and one Unicode file name.
        expected_valid = ["Zulu.ASI", "计数器.aSi"]
        for filename in expected_valid:
            self.copy_counter(directory, filename)
        invalid_name = "损坏.ASI"
        (directory / invalid_name).write_bytes(b"not a Windows DLL")
        no_exports_name = "NoPlugin.ASI"
        shutil.copy2(self.runtime_path, directory / no_exports_name)
        nested = directory / "nested"
        nested.mkdir()
        self.copy_counter(nested, "ignored.asi")
        (directory / "readme.txt").write_text("not an ASI", encoding="utf-8")

        log_path = directory / "asi.log"
        log_path.write_text(LOG_PREFIX, encoding="utf-8")
        started_at = datetime.now()
        session = self.make_session(directory)

        scan_result = self.scan(session)
        contents, events = read_log(log_path, historical_prefix=LOG_PREFIX)
        self.assertEqual(scan_result, (2, 2), f"scan counts/log events: {scan_result}, {events}")
        self.assertTrue(contents.startswith(LOG_PREFIX), "asi.log was replaced instead of appended")
        self.assertIn("计数器.aSi", contents, "UTF-8 log lost the Unicode filename")
        self.assertEqual(events[0]["message"], "ASI 加载器已启动")
        self.assert_log_contract(events)
        self.assert_local_log_times(events, started_at, datetime.now())

        load_records = [
            LOAD_LINE_PATTERN.fullmatch(event["message"])
            for event in events
            if LOAD_LINE_PATTERN.fullmatch(event["message"])
        ]
        loaded = [record.group("filename") for record in load_records if record.group("result") == "成功"]
        failed = [record.group("filename") for record in load_records if record.group("result") == "失败"]
        self.assertEqual(set(loaded), set(expected_valid))
        self.assertEqual(
            loaded,
            sorted(expected_valid, key=str.casefold),
            "scan did not load plugins in case-insensitive filename order",
        )
        self.assertEqual(set(failed), {invalid_name, no_exports_name})
        self.assert_failure_diagnostic(
            events,
            invalid_name,
            "失败原因：文件不是有效的 Windows x64 动态库（SDK 状态 -9，Windows 错误 193）",
        )
        self.assert_failure_diagnostic(
            events,
            no_exports_name,
            "失败原因：缺少插件导出 shvi_plugin_abi_version（SDK 状态 -9，Windows 错误 127）",
        )
        self.assertEqual(
            [event["message"] for event in events if event["message"].startswith("ASI 加载器已")],
            ["ASI 加载器已启动"],
        )

        check(self.context_tick(session["context"]), "tick loaded ASIs")
        self.assertEqual(session["dispatch_calls"], 4, "both valid plugins must tick once")

        loaded_again, failed_again = self.scan(session)
        self.assertEqual((loaded_again, failed_again), (0, 2), "repeat scan counts changed")
        check(self.context_tick(session["context"]), "tick after duplicate scan")
        self.assertEqual(session["dispatch_calls"], 8, "repeat scan restarted or duplicated a plugin")
        _contents, events_after_rescan = read_log(log_path, historical_prefix=LOG_PREFIX)
        self.assert_log_contract(events_after_rescan)
        self.assert_local_log_times(events_after_rescan, started_at, datetime.now())
        self.assertEqual(
            [
                record.group("filename")
                for event in events_after_rescan
                if (record := LOAD_LINE_PATTERN.fullmatch(event["message"]))
                and record.group("result") == "成功"
            ],
            loaded,
            "repeat scan emitted another successful load event",
        )
        self.assert_failure_diagnostic(
            events_after_rescan,
            invalid_name,
            "失败原因：文件不是有效的 Windows x64 动态库（SDK 状态 -9，Windows 错误 193）",
        )
        self.assert_failure_diagnostic(
            events_after_rescan,
            no_exports_name,
            "失败原因：缺少插件导出 shvi_plugin_abi_version（SDK 状态 -9，Windows 错误 127）",
        )
        self.assertFalse(
            any(event["message"].startswith("卸载 ") for event in events_after_rescan)
        )

        self.close_session(session)
        _contents, final_events = read_log(log_path, historical_prefix=LOG_PREFIX)
        self.assert_log_contract(final_events)
        self.assert_local_log_times(final_events, started_at, datetime.now())
        load_order = [
            record.group("filename")
            for event in final_events
            if (record := LOAD_LINE_PATTERN.fullmatch(event["message"]))
            and record.group("result") == "成功"
        ]
        unload_order = [
            record.group("filename")
            for event in final_events
            if (record := UNLOAD_LINE_PATTERN.fullmatch(event["message"]))
        ]
        self.assertEqual(unload_order, list(reversed(load_order)), "plugins did not stop/unload in reverse order")
        self.assertEqual(
            [event["message"] for event in final_events if event["message"].startswith("ASI 加载器已")],
            ["ASI 加载器已启动", "ASI 加载器已关闭"],
        )

    def test_explicit_load_returns_module_and_state_for_counter(self):
        directory = self.temp_directory()
        plugin = self.copy_counter(directory, "explicit plugin.ASI")
        started_at = datetime.now()
        session = self.make_session(directory)

        module, state = PTR(), PTR()
        check(
            self.asi_load(session["context"], str(plugin.resolve()), C.byref(module), C.byref(state)),
            "explicitly load counter ASI",
        )
        self.assertTrue(module.value)
        self.assertTrue(state.value)
        self.assertEqual(self.counter_read(module, state), (0, 0))

        check(self.context_tick(session["context"]), "tick explicitly loaded ASI")
        self.assertEqual(self.counter_read(module, state), (1, 987654321))
        self.close_session(session)

        _contents, events = read_log(directory / "asi.log")
        self.assert_log_contract(events)
        self.assert_local_log_times(events, started_at, datetime.now())
        self.assertEqual(
            [event["message"] for event in events],
            [
                "ASI 加载器已启动",
                "加载 explicit plugin.ASI [成功]",
                "卸载 explicit plugin.ASI [成功]",
                "ASI 加载器已关闭",
            ],
        )

    def test_empty_directory_scans_cleanly(self):
        directory = self.temp_directory()
        started_at = datetime.now()
        session = self.make_session(directory)
        self.assertEqual(self.scan(session), (0, 0))
        self.close_session(session)

        _contents, events = read_log(directory / "asi.log")
        self.assert_log_contract(events)
        self.assert_local_log_times(events, started_at, datetime.now())
        self.assertEqual(
            [event["message"] for event in events],
            ["ASI 加载器已启动", "ASI 加载器已关闭"],
        )

    def test_destroy_context_implicitly_stops_and_unloads_plugins(self):
        directory = self.temp_directory()
        plugin_name = "清理测试.ASI"
        self.copy_counter(directory, plugin_name)
        started_at = datetime.now()
        session = self.make_session(directory)
        self.assertEqual(self.scan(session), (1, 0))
        check(self.context_tick(session["context"]), "tick before implicit cleanup")
        self.assertEqual(session["dispatch_calls"], 2)

        self.destroy_session(session)
        _contents, events = read_log(directory / "asi.log")
        self.assert_log_contract(events)
        self.assert_local_log_times(events, started_at, datetime.now())
        self.assertEqual(
            [event["message"] for event in events],
            [
                "ASI 加载器已启动",
                f"加载 {plugin_name} [成功]",
                f"卸载 {plugin_name} [成功]",
                "ASI 加载器已关闭",
            ],
        )


if __name__ == "__main__":
    if len(sys.argv) != 2:
        raise SystemExit(f"usage: {Path(sys.argv[0]).name} <binary-directory>")
    BIN_DIR = sys.argv[1]
    unittest.main(argv=[sys.argv[0]], verbosity=2)
