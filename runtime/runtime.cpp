#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <bcrypt.h>
#include <objbase.h>

#include "shvi/plugin.h"

#include <array>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <memory>
#include <mutex>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>

namespace {

namespace fs = std::filesystem;

struct ExecutableFile {
    explicit ExecutableFile(const wchar_t* path)
        : handle(CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
              FILE_FLAG_SEQUENTIAL_SCAN, nullptr)) {}

    ~ExecutableFile()
    {
        if (handle != INVALID_HANDLE_VALUE) {
            CloseHandle(handle);
        }
    }

    ExecutableFile(const ExecutableFile&) = delete;
    ExecutableFile& operator=(const ExecutableFile&) = delete;

    HANDLE handle;
};

struct Sha256 {
    ~Sha256()
    {
        if (hash) {
            BCryptDestroyHash(hash);
        }
        if (algorithm) {
            BCryptCloseAlgorithmProvider(algorithm, 0);
        }
    }

    BCRYPT_ALG_HANDLE algorithm = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
};

std::optional<std::string> hash_executable(HANDLE file)
{
    Sha256 sha;
    if (GetFileType(file) != FILE_TYPE_DISK ||
        BCryptOpenAlgorithmProvider(&sha.algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0) < 0 ||
        BCryptCreateHash(sha.algorithm, &sha.hash, nullptr, 0, nullptr, 0, 0) < 0) {
        return std::nullopt;
    }

    std::array<UCHAR, 64 * 1024> buffer;
    for (;;) {
        DWORD read = 0;
        if (!ReadFile(file, buffer.data(), static_cast<DWORD>(buffer.size()), &read, nullptr)) {
            return std::nullopt;
        }
        if (read == 0) {
            break;
        }
        if (BCryptHashData(sha.hash, buffer.data(), read, 0) < 0) {
            return std::nullopt;
        }
    }

    std::array<UCHAR, 32> digest;
    if (BCryptFinishHash(sha.hash, digest.data(), static_cast<ULONG>(digest.size()), 0) < 0) {
        return std::nullopt;
    }
    constexpr char hex[] = "0123456789abcdef";
    std::string fingerprint;
    for (const auto byte : digest) {
        fingerprint += hex[byte >> 4];
        fingerprint += hex[byte & 0x0f];
    }
    return fingerprint;
}

using BuildManifest = std::unordered_map<std::string, std::string>;
int module_marker;

std::optional<BuildManifest> read_build_manifest()
{
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&module_marker), &module)) {
        return std::nullopt;
    }

    std::wstring module_path(32768, L'\0');
    const DWORD length = GetModuleFileNameW(module, module_path.data(), static_cast<DWORD>(module_path.size()));
    if (length == 0 || length >= module_path.size()) {
        return std::nullopt;
    }
    module_path.resize(length);
    std::ifstream file(fs::path(module_path).parent_path() / L"supported_builds.tsv", std::ios::binary);
    if (!file) {
        return std::nullopt;
    }

    constexpr size_t manifest_limit = 64 * 1024;
    std::string bytes(manifest_limit + 1, '\0');
    file.read(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    if (file.bad() || file.gcount() > manifest_limit) {
        return std::nullopt;
    }
    bytes.resize(static_cast<size_t>(file.gcount()));
    std::istringstream lines(std::move(bytes));
    BuildManifest builds;
    for (std::string line; std::getline(lines, line);) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty() || line.front() == '#') {
            continue;
        }
        if (line.size() < 66 || line[64] != '\t' || line.size() > 193) {
            return std::nullopt;
        }
        std::string fingerprint = line.substr(0, 64);
        for (auto& digit : fingerprint) {
            if (digit >= 'A' && digit <= 'F') {
                digit = static_cast<char>(digit - 'A' + 'a');
            }
            if (!((digit >= '0' && digit <= '9') || (digit >= 'a' && digit <= 'f'))) {
                return std::nullopt;
            }
        }
        const std::string build = line.substr(65);
        if (build.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789._-") !=
                std::string::npos || !builds.emplace(std::move(fingerprint), build).second) {
            return std::nullopt;
        }
    }
    if (builds.empty()) {
        return std::nullopt;
    }
    return builds;
}

std::optional<std::string> make_session_id()
{
    GUID guid;
    wchar_t text[39];
    if (FAILED(CoCreateGuid(&guid)) || StringFromGUID2(guid, text, ARRAYSIZE(text)) == 0) {
        return std::nullopt;
    }
    std::string id;
    for (const wchar_t* character = text + 1; character != text + 37; ++character) {
        id += static_cast<char>(*character);
    }
    return id;
}

bool belongs_to_plugin(HMODULE module, LPCWSTR address) noexcept
{
    HMODULE owner = nullptr;
    return address && GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, address, &owner) && owner == module;
}

int callback_exception_filter(DWORD code) noexcept
{
    switch (code) {
    case EXCEPTION_ACCESS_VIOLATION:
    case EXCEPTION_IN_PAGE_ERROR:
    case EXCEPTION_ILLEGAL_INSTRUCTION:
    case EXCEPTION_INT_DIVIDE_BY_ZERO:
    case EXCEPTION_INT_OVERFLOW:
    case EXCEPTION_FLT_DIVIDE_BY_ZERO:
        return EXCEPTION_EXECUTE_HANDLER;
    default:
        return EXCEPTION_CONTINUE_SEARCH;
    }
}

// Keep SEH frames free of C++ objects that require stack unwinding.
template <typename Callback, typename... Args>
bool call_with_seh(Callback callback, Args... args)
{
    __try {
        callback(args...);
        return true;
    } __except (callback_exception_filter(GetExceptionCode())) {
        return false;
    }
}

template <typename Callback, typename... Args>
bool call_plugin(Callback callback, Args... args) noexcept
{
    try {
        return call_with_seh(callback, args...);
    } catch (...) {
        return false;
    }
}

struct Session {
    HMODULE module = nullptr;
    shvi_plugin_api api{};
    void* context = nullptr;
    bool started = false;
    shvi_coordinates_hud_fn hud = nullptr;
    std::optional<uint64_t> last_update;
};

void stop_session(Session& session) noexcept
{
    if (session.started || session.context) {
        call_plugin(session.api.stop, session.context);
    }
    if (session.hud) {
        call_plugin(session.hud, nullptr);
    }
    if (session.module) {
        FreeLibrary(session.module);
    }
    session = {};
}

struct SessionCleanup {
    void operator()(Session* session) const noexcept { stop_session(*session); }
};

std::mutex session_lock;
Session active;
thread_local bool inside_runtime = false;

struct RuntimeCall {
    RuntimeCall() noexcept { inside_runtime = true; }
    ~RuntimeCall() { inside_runtime = false; }
};

int32_t open_session(const wchar_t* game_exe, const wchar_t* plugin_path, const wchar_t* log_dir,
    shvi_coordinates_hud_fn sink)
{
    const auto game_path = fs::absolute(fs::path(game_exe));
    const auto plugin_file = fs::absolute(fs::path(plugin_path));
    const auto logs = fs::absolute(fs::path(log_dir));

    // Verify the selected executable's bytes and hold it against writes or
    // replacement until plugin startup completes.
    const auto builds = read_build_manifest();
    if (!builds) {
        return SHVI_OPEN_MANIFEST_ERROR;
    }
    const ExecutableFile executable(game_path.c_str());
    if (executable.handle == INVALID_HANDLE_VALUE) {
        return SHVI_OPEN_EXECUTABLE_IO_ERROR;
    }
    const auto digest = hash_executable(executable.handle);
    if (!digest) {
        return SHVI_OPEN_EXECUTABLE_IO_ERROR;
    }
    const auto build = builds->find(*digest);
    if (build == builds->end()) {
        return SHVI_OPEN_UNSUPPORTED_BUILD;
    }
    const auto session_id = make_session_id();
    if (!session_id) {
        return SHVI_OPEN_INTERNAL_ERROR;
    }

    Session pending;
    const std::unique_ptr<Session, SessionCleanup> cleanup(&pending);
    pending.module = LoadLibraryExW(plugin_file.c_str(), nullptr,
        LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!pending.module) {
        return SHVI_OPEN_PLUGIN_LOAD_FAILED;
    }
    const auto exported = GetProcAddress(pending.module, "shvi_plugin_get_api");
    if (!belongs_to_plugin(pending.module, reinterpret_cast<LPCWSTR>(exported))) {
        return SHVI_OPEN_PLUGIN_ABI_MISMATCH;
    }
    const auto get_api = reinterpret_cast<shvi_plugin_get_api_fn>(exported);
    int32_t callback_status = -1;
    const auto query = [&] { callback_status = get_api(SHVI_PLUGIN_ABI_VERSION, &pending.api); };
    if (!call_plugin(query) || callback_status != 0 ||
        pending.api.struct_size != sizeof(shvi_plugin_api) ||
        pending.api.abi_version != SHVI_PLUGIN_ABI_VERSION ||
        !belongs_to_plugin(pending.module, reinterpret_cast<LPCWSTR>(pending.api.start)) ||
        !belongs_to_plugin(pending.module, reinterpret_cast<LPCWSTR>(pending.api.update)) ||
        !belongs_to_plugin(pending.module, reinterpret_cast<LPCWSTR>(pending.api.stop))) {
        return SHVI_OPEN_PLUGIN_ABI_MISMATCH;
    }

    const shvi_plugin_start_info info{
        sizeof(info), SHVI_PLUGIN_ABI_VERSION, session_id->c_str(), build->second.c_str(), logs.c_str()};
    callback_status = -1;
    const auto entry = sink ? GetProcAddress(pending.module, "shvi_plugin_start_with_coordinates_hud") : nullptr;
    if (entry && !belongs_to_plugin(pending.module, reinterpret_cast<LPCWSTR>(entry))) {
        return SHVI_OPEN_PLUGIN_ABI_MISMATCH;
    }
    pending.hud = entry ? sink : nullptr;
    const auto start = [&] {
        callback_status = entry
            ? reinterpret_cast<shvi_plugin_start_hud_fn>(entry)(&info, &pending.context, sink)
            : pending.api.start(&info, &pending.context);
    };
    if (!call_plugin(start) || callback_status != 0) {
        return SHVI_OPEN_PLUGIN_START_FAILED;
    }
    pending.started = true;
    active = std::exchange(pending, Session{});
    return SHVI_OPEN_OK;
}

} // namespace

int32_t SHVI_CALL shvi_open(uint32_t abi, const wchar_t* game_exe,
    const wchar_t* plugin_path, const wchar_t* log_dir) noexcept
{
    return shvi_open_with_coordinates_hud(abi, game_exe, plugin_path, log_dir, nullptr);
}

int32_t SHVI_CALL shvi_open_with_coordinates_hud(uint32_t abi, const wchar_t* game_exe,
    const wchar_t* plugin_path, const wchar_t* log_dir, shvi_coordinates_hud_fn sink) noexcept
{
    if (abi != SHVI_ABI_VERSION) {
        return SHVI_OPEN_ABI_MISMATCH;
    }
    if (!game_exe || !*game_exe || !plugin_path || !*plugin_path || !log_dir || !*log_dir) {
        return SHVI_OPEN_INVALID_ARGUMENT;
    }
    if (inside_runtime) {
        return SHVI_OPEN_BUSY;
    }
    const RuntimeCall call;
    try {
        const std::lock_guard<std::mutex> lock(session_lock);
        return active.started ? SHVI_OPEN_BUSY : open_session(game_exe, plugin_path, log_dir, sink);
    } catch (...) {
        return SHVI_OPEN_INTERNAL_ERROR;
    }
}

void SHVI_CALL shvi_update(uint64_t update_seq, int32_t state, int32_t ped, float x, float y, float z) noexcept
{
    if (inside_runtime) {
        return;
    }
    const RuntimeCall call;
    try {
        const std::lock_guard<std::mutex> lock(session_lock);
        if (!active.started || (active.last_update && update_seq <= *active.last_update)) {
            return;
        }
        active.last_update = update_seq;
        if (state == SHVI_SNAPSHOT_VALID && !(std::isfinite(x) && std::isfinite(y) && std::isfinite(z))) {
            state = SHVI_SNAPSHOT_UNAVAILABLE;
        }
        if (state != SHVI_SNAPSHOT_VALID && state != SHVI_SNAPSHOT_NO_PLAYER) {
            state = SHVI_SNAPSHOT_UNAVAILABLE;
        }
        const bool valid = state == SHVI_SNAPSHOT_VALID;
        const shvi_snapshot snapshot{update_seq, state, valid ? ped : 0,
            valid ? x : 0.0f, valid ? y : 0.0f, valid ? z : 0.0f, 0};
        if (!call_plugin(active.api.update, active.context, &snapshot)) {
            stop_session(active);
        }
    } catch (...) {
    }
}

void SHVI_CALL shvi_close(void) noexcept
{
    if (inside_runtime) {
        return;
    }
    const RuntimeCall call;
    try {
        const std::lock_guard<std::mutex> lock(session_lock);
        stop_session(active);
    } catch (...) {
    }
}
