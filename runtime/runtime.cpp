#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <bcrypt.h>
#include <objbase.h>

#include "shvi/trainer.h"
#include "shvi/overlay.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <memory>
#include <mutex>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <system_error>
#include <unordered_map>
#include <utility>
#include <vector>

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

struct PluginCandidate {
    std::wstring name;
    fs::path file;
};

struct DirectorySearch {
    explicit DirectorySearch(HANDLE search_handle) : handle(search_handle) {}
    ~DirectorySearch() { FindClose(handle); }

    DirectorySearch(const DirectorySearch&) = delete;
    DirectorySearch& operator=(const DirectorySearch&) = delete;

    HANDLE handle;
};

bool is_asi_filename(std::wstring_view name) noexcept
{
    constexpr std::wstring_view suffix = L".asi";
    if (name.size() < suffix.size()) {
        return false;
    }
    name.remove_prefix(name.size() - suffix.size());
    const int length = static_cast<int>(suffix.size());
    return CompareStringOrdinal(name.data(), length, suffix.data(), length, TRUE) == CSTR_EQUAL;
}

DWORD collect_plugin_candidates(const fs::path& directory, std::vector<PluginCandidate>& candidates)
{
    WIN32_FIND_DATAW entry{};
    const auto pattern = directory / L"*";
    const auto handle = FindFirstFileW(pattern.c_str(), &entry);
    if (handle == INVALID_HANDLE_VALUE) {
        const DWORD error = GetLastError();
        if (error != ERROR_FILE_NOT_FOUND && error != ERROR_PATH_NOT_FOUND) {
            return error;
        }
        // Distinguish a missing or empty directory from an existing file.
        const DWORD attributes = GetFileAttributesW(directory.c_str());
        if (attributes == INVALID_FILE_ATTRIBUTES) {
            const DWORD attributes_error = GetLastError();
            return attributes_error == ERROR_FILE_NOT_FOUND || attributes_error == ERROR_PATH_NOT_FOUND
                ? ERROR_SUCCESS : attributes_error;
        }
        if (!(attributes & FILE_ATTRIBUTE_DIRECTORY)) {
            return ERROR_DIRECTORY;
        }
        return error == ERROR_FILE_NOT_FOUND ? ERROR_SUCCESS : error;
    }

    const DirectorySearch search(handle);
    do {
        if (!(entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && is_asi_filename(entry.cFileName)) {
            candidates.push_back({entry.cFileName, directory / entry.cFileName});
        }
    } while (FindNextFileW(search.handle, &entry));
    const DWORD error = GetLastError();
    if (error != ERROR_NO_MORE_FILES) {
        return error;
    }

    std::sort(candidates.begin(), candidates.end(), [](const PluginCandidate& left, const PluginCandidate& right) {
        const int order = CompareStringOrdinal(left.name.c_str(), -1, right.name.c_str(), -1, TRUE);
        return order == CSTR_EQUAL ? left.name < right.name : order == CSTR_LESS_THAN;
    });
    return ERROR_SUCCESS;
}

struct Plugin {
    HMODULE module = nullptr;
    shvi_plugin_api api{};
    void* context = nullptr;
    bool started = false;
    bool update_failed = false;
    shvi_coordinates_hud_fn hud = nullptr;
    shvi_plugin_render_overlay_fn overlay = nullptr;
};

void stop_plugin(Plugin& plugin) noexcept
{
    if (plugin.started || plugin.context) {
        call_plugin(plugin.api.stop, plugin.context);
    }
    if (plugin.hud) {
        call_plugin(plugin.hud, nullptr);
    }
    if (plugin.module) {
        FreeLibrary(plugin.module);
    }
    plugin = {};
}

struct PluginCleanup {
    void operator()(Plugin* plugin) const noexcept { stop_plugin(*plugin); }
};

enum class OpenTarget {
    single_plugin,
    plugin_directory,
};

struct Session {
    OpenTarget target;
    std::vector<Plugin> plugins;
    std::optional<uint64_t> last_update;
    HMODULE overlay_owner = nullptr;
    uint64_t source_revision = 0;
    uint64_t overlay_revision = 0;
};

void stop_session(Session& session) noexcept
{
    for (auto plugin = session.plugins.rbegin(); plugin != session.plugins.rend(); ++plugin) {
        stop_plugin(*plugin);
    }
    session.plugins.clear();
}

struct SessionCleanup {
    void operator()(Session* session) const noexcept { stop_session(*session); }
};

std::mutex session_lock;
std::optional<Session> active;
thread_local bool inside_runtime = false;

struct RuntimeCall {
    RuntimeCall() noexcept { inside_runtime = true; }
    ~RuntimeCall() { inside_runtime = false; }
};

void close_active_session() noexcept
{
    if (active) {
        stop_session(*active);
        active.reset();
    }
}

int32_t start_plugin(Session& session, const fs::path& plugin_file, const shvi_plugin_start_info& info,
    shvi_coordinates_hud_fn sink, shvi_trainer_command_fn trainer)
{
    Plugin pending;
    std::unique_ptr<Plugin, PluginCleanup> cleanup(&pending);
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

    callback_status = -1;
    const auto trainer_entry = trainer ? GetProcAddress(pending.module, "shvi_plugin_start_with_trainer") : nullptr;
    const auto hud_entry = sink && !trainer_entry
        ? GetProcAddress(pending.module, "shvi_plugin_start_with_coordinates_hud") : nullptr;
    const auto optional_entry = trainer_entry ? trainer_entry : hud_entry;
    if (optional_entry && !belongs_to_plugin(pending.module, reinterpret_cast<LPCWSTR>(optional_entry))) {
        return SHVI_OPEN_PLUGIN_ABI_MISMATCH;
    }
    if (const auto overlay = GetProcAddress(pending.module, "shvi_plugin_render_overlay")) {
        if (!belongs_to_plugin(pending.module, reinterpret_cast<LPCWSTR>(overlay))) {
            return SHVI_OPEN_PLUGIN_ABI_MISMATCH;
        }
        pending.overlay = reinterpret_cast<shvi_plugin_render_overlay_fn>(overlay);
    }
    pending.hud = hud_entry ? sink : nullptr;
    const auto start = [&] {
        if (trainer_entry) {
            callback_status = reinterpret_cast<shvi_plugin_start_trainer_fn>(trainer_entry)(&info, &pending.context, trainer);
        } else if (hud_entry) {
            callback_status = reinterpret_cast<shvi_plugin_start_hud_fn>(hud_entry)(&info, &pending.context, sink);
        } else {
            callback_status = pending.api.start(&info, &pending.context);
        }
    };
    if (!call_plugin(start) || callback_status != 0) {
        return SHVI_OPEN_PLUGIN_START_FAILED;
    }
    pending.started = true;
    session.plugins.push_back(pending);
    cleanup.release();
    return SHVI_OPEN_OK;
}

int32_t open_session(OpenTarget target, const wchar_t* game_exe, const wchar_t* plugins_path,
    const wchar_t* log_dir, shvi_coordinates_hud_fn sink, shvi_plugin_report_fn report,
    shvi_trainer_command_fn trainer, DWORD& directory_error)
{
    const auto game_path = fs::absolute(fs::path(game_exe));
    auto plugin_location = fs::path(plugins_path);
    if (target == OpenTarget::plugin_directory) {
        std::error_code path_error;
        plugin_location = fs::absolute(plugin_location, path_error);
        if (path_error) {
            directory_error = static_cast<DWORD>(path_error.value());
            return SHVI_OPEN_PLUGIN_DIRECTORY_ERROR;
        }
        if (!plugin_location.has_filename() && plugin_location.has_relative_path()) {
            plugin_location = plugin_location.parent_path();
        }
    } else {
        plugin_location = fs::absolute(plugin_location);
    }
    const auto logs = fs::absolute(fs::path(log_dir));

    // Verify the selected executable's bytes and hold it against writes or
    // replacement until all plugin startup callbacks complete.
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

    std::vector<PluginCandidate> candidates;
    if (target == OpenTarget::plugin_directory) {
        directory_error = collect_plugin_candidates(plugin_location, candidates);
        if (directory_error != ERROR_SUCCESS) {
            return SHVI_OPEN_PLUGIN_DIRECTORY_ERROR;
        }
    } else {
        candidates.push_back({{}, std::move(plugin_location)});
    }

    Session pending{target, {}, {}};
    std::unique_ptr<Session, SessionCleanup> cleanup(&pending);
    pending.plugins.reserve(candidates.size());
    const shvi_plugin_start_info info{
        sizeof(info), SHVI_PLUGIN_ABI_VERSION, session_id->c_str(), build->second.c_str(), logs.c_str()};
    for (const auto& candidate : candidates) {
        const int32_t status = start_plugin(pending, candidate.file, info, sink, trainer);
        if (status != SHVI_OPEN_OK && target == OpenTarget::single_plugin) {
            return status;
        }
        if (report) {
            call_plugin(report, candidate.name.c_str(), status);
        }
    }
    active.emplace(std::move(pending));
    cleanup.release();
    return SHVI_OPEN_OK;
}

int32_t open_runtime(OpenTarget target, uint32_t abi, const wchar_t* game_exe, const wchar_t* plugins_path,
    const wchar_t* log_dir, shvi_coordinates_hud_fn sink, shvi_plugin_report_fn report,
    shvi_trainer_command_fn trainer, DWORD& directory_error) noexcept
{
    if (abi != SHVI_ABI_VERSION) {
        return SHVI_OPEN_ABI_MISMATCH;
    }
    if (!game_exe || !*game_exe || !plugins_path || !*plugins_path || !log_dir || !*log_dir) {
        return SHVI_OPEN_INVALID_ARGUMENT;
    }
    if (inside_runtime) {
        return SHVI_OPEN_BUSY;
    }
    const RuntimeCall call;
    try {
        const std::lock_guard<std::mutex> lock(session_lock);
        return active ? SHVI_OPEN_BUSY : open_session(target, game_exe, plugins_path, log_dir,
            sink, report, trainer, directory_error);
    } catch (...) {
        return SHVI_OPEN_INTERNAL_ERROR;
    }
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
    DWORD directory_error = ERROR_SUCCESS;
    return open_runtime(OpenTarget::single_plugin, abi, game_exe, plugin_path, log_dir,
        sink, nullptr, nullptr, directory_error);
}

int32_t SHVI_CALL shvi_open_directory(uint32_t abi, const wchar_t* game_exe,
    const wchar_t* plugins_dir, const wchar_t* log_dir, shvi_coordinates_hud_fn sink,
    shvi_plugin_report_fn report) noexcept
{
    return shvi_open_directory_with_trainer(abi, game_exe, plugins_dir, log_dir, sink, report, nullptr);
}

int32_t SHVI_CALL shvi_open_directory_with_trainer(uint32_t abi, const wchar_t* game_exe,
    const wchar_t* plugins_dir, const wchar_t* log_dir, shvi_coordinates_hud_fn sink,
    shvi_plugin_report_fn report, shvi_trainer_command_fn trainer) noexcept
{
    DWORD directory_error = ERROR_SUCCESS;
    const int32_t status = open_runtime(OpenTarget::plugin_directory, abi, game_exe, plugins_dir, log_dir,
        sink, report, trainer, directory_error);
    if (status == SHVI_OPEN_PLUGIN_DIRECTORY_ERROR) {
        SetLastError(directory_error);
    }
    return status;
}

void SHVI_CALL shvi_update(uint64_t update_seq, int32_t state, int32_t ped, float x, float y, float z) noexcept
{
    if (inside_runtime) {
        return;
    }
    const RuntimeCall call;
    try {
        const std::lock_guard<std::mutex> lock(session_lock);
        if (!active || (active->last_update && update_seq <= *active->last_update)) {
            return;
        }
        active->last_update = update_seq;
        if (state == SHVI_SNAPSHOT_VALID && !(std::isfinite(x) && std::isfinite(y) && std::isfinite(z))) {
            state = SHVI_SNAPSHOT_UNAVAILABLE;
        }
        if (state != SHVI_SNAPSHOT_VALID && state != SHVI_SNAPSHOT_NO_PLAYER) {
            state = SHVI_SNAPSHOT_UNAVAILABLE;
        }
        const bool valid = state == SHVI_SNAPSHOT_VALID;
        const shvi_snapshot snapshot{update_seq, state, valid ? ped : 0,
            valid ? x : 0.0f, valid ? y : 0.0f, valid ? z : 0.0f, 0};
        for (auto& plugin : active->plugins) {
            if (plugin.update_failed || call_plugin(plugin.api.update, plugin.context, &snapshot)) {
                continue;
            }
            if (active->target == OpenTarget::single_plugin) {
                close_active_session();
                return;
            }
            plugin.update_failed = true;
        }
    } catch (...) {
    }
}

namespace {
struct OverlayDelivery {
    uint32_t width, height;
    shvi_overlay_sink_fn sink;
    void* user;
    Session& session;
    HMODULE owner = nullptr;
    bool delivered = false;
};

void SHVI_CALL deliver_overlay(void* opaque, const shvi_overlay_image* image)
{
    auto& frame = *static_cast<OverlayDelivery*>(opaque);
    if (frame.delivered || !image || !image->rgba || !image->width || !image->height ||
        image->width > frame.width || image->x > frame.width - image->width ||
        image->height > frame.height || image->y > frame.height - image->height ||
        image->stride < uint64_t(image->width) * 4) {
        return;
    }
    auto& session = frame.session;
    if (session.overlay_owner != frame.owner || session.source_revision != image->revision) {
        session.overlay_owner = frame.owner;
        session.source_revision = image->revision;
        ++session.overlay_revision;
    }
    shvi_overlay_image outgoing = *image;
    outgoing.revision = session.overlay_revision;
    frame.delivered = true;
    frame.sink(frame.user, &outgoing);
}
} // namespace

void SHVI_CALL shvi_render_overlay(uint32_t width, uint32_t height, shvi_overlay_sink_fn sink, void* user) noexcept
{
    if (inside_runtime || !sink || !width || !height) return;
    const RuntimeCall call;
    try {
        const std::lock_guard<std::mutex> lock(session_lock);
        if (!active) return;
        OverlayDelivery frame{width, height, sink, user, *active};
        for (auto& plugin : active->plugins) {
            if (!plugin.overlay || plugin.update_failed) continue;
            frame.owner = plugin.module;
            if (!call_plugin(plugin.overlay, plugin.context, width, height, deliver_overlay, &frame)) {
                plugin.overlay = nullptr;
            }
            if (frame.delivered) return;
        }
        active->overlay_owner = nullptr;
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
        close_active_session();
    } catch (...) {
    }
}
