"""Windows x64 plugin host for a fingerprinted Xbox package on disk."""
import ctypes as C
import os
from itertools import repeat
from pathlib import Path


U64 = C.c_uint64
PTR = C.c_void_p
DISPATCH = C.CFUNCTYPE(C.c_int32, PTR, U64, C.POINTER(U64), C.c_uint32, C.POINTER(U64))
SCRIPT_ARCHIVE_SIZE = 1
PRESENT_TOKEN = 2
ABI_VERSION = 1
ASI_LOG_NAME = "asi.log"


class HostAPI(C.Structure):
    _fields_ = [("struct_size", C.c_uint32), ("abi_version", C.c_uint32),
                ("dispatch_native", DISPATCH), ("user_data", PTR)]


def bind(module, name, *args, result_type=C.c_int32):
    function = getattr(module, name)
    function.argtypes = list(args)
    function.restype = result_type
    return function


def check(status, operation):
    if status != 0:
        raise RuntimeError(f"{operation} returned SDK status {status}")


def _read_sample(module, state, tick_count, size, last_token):
    if not module or not state:
        raise RuntimeError("sample load did not return a module and state")
    # The DLL owns both handles until shvi_asi_close. This only resolves exports.
    counter = C.CDLL("shvi_counter.asi", handle=module.value)
    read = bind(counter, "shvi_counter_read", PTR, C.POINTER(U64), C.POINTER(U64))
    read_token = bind(counter, "shvi_counter_read_present_token", PTR, C.POINTER(U64))
    queries, received = U64(), U64()
    check(read(state, C.byref(queries), C.byref(received)), "read sample result")
    if (queries.value, received.value) != (tick_count, size):
        raise RuntimeError("sample did not receive the measured archive size on each tick")
    result = {"script_archive_bytes": received.value}
    present = U64()
    token_status = read_token(state, C.byref(present))
    if last_token is not None:
        check(token_status, "read present token")
        if present.value != last_token:
            raise RuntimeError("sample received a different frame token")
        result["last_present_token"] = present.value
    elif token_status != -4:
        raise RuntimeError("sample reported a frame token outside a present event")
    return result


def run_plugin(report, bin_dir, ticks, plugin_path=None, *, event_tokens=None):
    return _run(report, bin_dir, ticks, plugin_path, None, event_tokens)


def run_plugins(report, bin_dir, ticks, asi_dir, *, event_tokens=None):
    return _run(report, bin_dir, ticks, None, asi_dir, event_tokens)


def _run(report, bin_dir, ticks, plugin_path, asi_dir, event_tokens):
    if report["status"] != "recognized":
        raise ValueError("plugins require a recognized package fingerprint")
    if os.name != "nt" or C.sizeof(PTR) != 8:
        raise ValueError("the plugin host requires 64-bit Windows Python")
    if not 1 <= ticks <= 10000:
        raise ValueError("ticks must be between 1 and 10000")
    directory = Path(bin_dir).resolve(strict=True)
    is_sample = asi_dir is None and plugin_path is None
    path = None
    if asi_dir is None:
        path = directory / "shvi_counter.asi" if is_sample else Path(plugin_path).resolve()
        asi_directory = path.parent
    else:
        asi_directory = Path(asi_dir).resolve(strict=True)
    size = report["files"]["script.rpf"]["bytes"]
    calls = 0
    active_token = None
    tick_count = 0

    @DISPATCH
    def dispatch(_user, op, _args, count, result):
        nonlocal calls
        if op not in (SCRIPT_ARCHIVE_SIZE, PRESENT_TOKEN):
            return -4  # SHVI_NOT_FOUND
        if count or not result:
            return -1  # SHVI_INVALID_ARGUMENT
        if op == PRESENT_TOKEN:
            if active_token is None:
                return -4
            result[0] = active_token
            return 0
        result[0] = size
        calls += 1
        return 0

    runtime = C.CDLL(str(directory / "ScriptHookVI.dll"))
    create = bind(runtime, "shvi_context_create", C.POINTER(HostAPI), C.POINTER(PTR))
    tick = bind(runtime, "shvi_context_tick", PTR)
    destroy = bind(runtime, "shvi_context_destroy", PTR)
    open_asi = bind(runtime, "shvi_asi_open", PTR, C.c_wchar_p)
    load_asi = bind(runtime, "shvi_asi_load", PTR, C.c_wchar_p, C.POINTER(PTR), C.POINTER(PTR))
    scan_asi = bind(runtime, "shvi_asi_scan", PTR, C.POINTER(C.c_uint32), C.POINTER(C.c_uint32))
    close_asi = bind(runtime, "shvi_asi_close", PTR)
    api = HostAPI(C.sizeof(HostAPI), ABI_VERSION, dispatch, None)
    context, module, state = PTR(), PTR(), PTR()
    report_data = {}
    check(create(C.byref(api), C.byref(context)), "create")
    try:
        check(open_asi(context, str(asi_directory)), "open ASI directory")
        try:
            if path is None:
                loaded, failed = C.c_uint32(), C.c_uint32()
                check(scan_asi(context, C.byref(loaded), C.byref(failed)), "scan ASI directory")
                report_data.update(loaded=loaded.value, failed=failed.value,
                                   asi_log=str(asi_directory / ASI_LOG_NAME))
            elif is_sample:
                check(load_asi(context, str(path), C.byref(module), C.byref(state)), "load sample")
            else:
                check(load_asi(context, str(path), None, None), "load plugin")

            tokens = event_tokens if event_tokens is not None else repeat(None, ticks)
            for token in tokens:
                active_token = token
                check(tick(context), "tick")
                tick_count += 1
            report_data["ticks"] = tick_count
            if is_sample:
                report_data.update(_read_sample(module, state, tick_count, size, active_token))
        finally:
            active_token = None
            check(close_asi(context), "close ASI loader")
        if is_sample:
            check(tick(context), "tick after stop")
            if calls != tick_count:
                raise RuntimeError("sample issued a package call after it stopped")
        report_data["script_archive_queries"] = calls
    finally:
        check(destroy(context), "destroy")
    return report_data
