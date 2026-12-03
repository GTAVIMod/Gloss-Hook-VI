"""Exercise the compiled DLLs with an offline host, including a 64-bit result."""
from pathlib import Path
import ctypes as C
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from package_host import (
    ABI_VERSION, DISPATCH, HostAPI, PRESENT_TOKEN, PTR, SCRIPT_ARCHIVE_SIZE,
    U64, bind, check, run_plugin,
)

NOT_FOUND = -4
TOKEN_SENTINEL = 0xA5A5A5A5A5A5A5A5


def verify_reentrant_stop(bin_dir, stop_operation):
    """Exercise one stop point after zero and missing-token results are committed."""
    directory = Path(bin_dir).resolve(strict=True)
    runtime = C.CDLL(str(directory / "ScriptHookVI.dll"))
    plugin = C.CDLL(str(directory / "shvi_counter.asi"))

    create = bind(runtime, "shvi_context_create", C.POINTER(HostAPI), C.POINTER(PTR))
    tick = bind(runtime, "shvi_context_tick", PTR)
    destroy = bind(runtime, "shvi_context_destroy", PTR)
    start = bind(plugin, "shvi_counter_start", PTR, C.POINTER(PTR))
    stop = bind(plugin, "shvi_counter_stop", PTR)
    read = bind(plugin, "shvi_counter_read", PTR, C.POINTER(U64), C.POINTER(U64))
    read_token = bind(plugin, "shvi_counter_read_present_token", PTR, C.POINTER(U64))

    active_token = 0
    archive_value = 0
    requests = []
    observations = []
    callback_errors = []
    observe_callbacks = False
    stop_enabled = False
    stop_attempted = False
    stop_status = None
    stop_request_position = None
    state, context = PTR(), PTR()

    def snapshot():
        queries, size = U64(), U64()
        read_status = read(state, C.byref(queries), C.byref(size))
        token = U64(TOKEN_SENTINEL)
        token_status = read_token(state, C.byref(token))
        return read_status, queries.value, size.value, token_status, token.value

    @DISPATCH
    def dispatch(_user, operation, _arguments, count, result):
        nonlocal state, stop_attempted, stop_status, stop_request_position
        if count != 0 or not result:
            callback_errors.append("dispatch received invalid arguments")
            return -1

        requests.append(operation)
        if observe_callbacks:
            observations.append((operation, *snapshot()))

        if operation == SCRIPT_ARCHIVE_SIZE:
            result[0] = archive_value
            status = 0
        elif operation == PRESENT_TOKEN:
            if active_token is None:
                status = NOT_FOUND
            else:
                result[0] = active_token
                status = 0
        else:
            return NOT_FOUND

        if stop_enabled and operation == stop_operation and not stop_attempted:
            stop_attempted = True
            stop_request_position = len(requests) - 1
            stop_status = stop(state)
            if stop_status == 0:
                # The active tick destroys the counter after this dispatch returns.
                state = PTR()
        return status

    api = HostAPI(C.sizeof(HostAPI), ABI_VERSION, dispatch, None)
    check(create(C.byref(api), C.byref(context)), "create regression host")
    try:
        check(start(context, C.byref(state)), "start counter")
        if not state:
            raise SystemExit("counter start returned a null state")

        active_token, archive_value = 0, 10
        check(tick(context), "tick with zero token")
        if snapshot() != (0, 1, 10, 0, 0):
            raise SystemExit("zero token was not committed as a present token")

        active_token, archive_value = None, 20
        check(tick(context), "tick with missing token")
        if snapshot() != (0, 2, 20, NOT_FOUND, TOKEN_SENTINEL):
            raise SystemExit("missing token was not distinguished from token zero")

        active_token, archive_value = 900, 30
        observe_callbacks = True
        stop_enabled = True
        check(tick(context), "tick with reentrant stop")
        if callback_errors:
            raise SystemExit("; ".join(callback_errors))
        if stop_status != 0:
            raise SystemExit(f"stop from operation {stop_operation} returned {stop_status}")

        expected_operations = [SCRIPT_ARCHIVE_SIZE]
        if stop_operation == PRESENT_TOKEN:
            expected_operations.append(PRESENT_TOKEN)
        expected_observations = [
            (operation, 0, 2, 20, NOT_FOUND, TOKEN_SENTINEL)
            for operation in expected_operations
        ]
        if observations != expected_observations:
            raise SystemExit(f"callback did not see the previous complete value: {observations}")
        expected_requests = [
            SCRIPT_ARCHIVE_SIZE, PRESENT_TOKEN,
            SCRIPT_ARCHIVE_SIZE, PRESENT_TOKEN,
            *expected_operations,
        ]
        if requests != expected_requests:
            raise SystemExit(f"unexpected host requests around stop: {requests}")
        if requests[stop_request_position:] != [stop_operation]:
            raise SystemExit(f"host issued a request after stop: {requests[stop_request_position:]}")

        request_count = len(requests)
        check(tick(context), "tick after stop")
        if len(requests) != request_count:
            raise SystemExit("counter queried the host after stop")
    finally:
        if state:
            check(stop(state), "cleanup counter")
        if context:
            check(destroy(context), "destroy regression host")


size = (1 << 32) + 901
fixture = {"status": "recognized", "files": {"script.rpf": {"bytes": size}}}
result = run_plugin(fixture, sys.argv[1], 4)
if result != {"ticks": 4, "script_archive_queries": 4, "script_archive_bytes": size}:
    raise SystemExit(f"sample result mismatch: {result}")

binary = Path(sys.argv[1]) / "shvi_counter.asi"
external = run_plugin(fixture, sys.argv[1], 2, binary)
if external != {"ticks": 2, "script_archive_queries": 2}:
    raise SystemExit(f"external plugin result mismatch: {external}")

from victory_trace import events
present = "2026-01-01T01:00:00Z DEBUG victory_gpu::frame: present token=508\n"
meter = "2026-01-01T01:00:00Z INFO victory_gpu::host: indirect mesh dispatches: the largest group count asked for 9\n"
records = ["DEBUG unrelated: present token=7\n", meter, present, present, present]
if list(events(records, "present", 2)) != [508, 508] or list(events(records, "meter", 3)) != [None]:
    raise SystemExit("trace event selection failed")
frames = run_plugin(fixture, sys.argv[1], 2, event_tokens=events(records, "present", 2))
if frames.get("last_present_token") != 508 or frames["ticks"] != 2:
    raise SystemExit("present token did not reach the script")
traced = run_plugin(fixture, sys.argv[1], 3, event_tokens=events(records, "meter", 3))
if traced["ticks"] != 1 or traced["script_archive_queries"] != 1:
    raise SystemExit("plugin did not follow trace cadence")
try:
    run_plugin(fixture, sys.argv[1], 2, event_tokens=events([meter], "present", 2))
except ValueError as exc:
    if "no VIctory present records" not in str(exc):
        raise
else:
    raise SystemExit("empty trace incorrectly accepted")

for operation in (SCRIPT_ARCHIVE_SIZE, PRESENT_TOKEN):
    verify_reentrant_stop(sys.argv[1], operation)
