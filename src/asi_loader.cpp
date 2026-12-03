#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include "runtime_internal.hpp"
#include "shvi/asi_loader.h"

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <list>
#include <memory>
#include <new>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {
using Version = uint32_t (SHVI_CALL*)();
using Start = shvi_status (SHVI_CALL*)(shvi_context*, void**);
using Stop = shvi_status (SHVI_CALL*)(void*);

struct Plugin {
    fs::path path;
    std::string filename;
    HMODULE module = nullptr;
    Stop stop = nullptr;
    void* state = nullptr;
    bool started = false;
};
}

struct shvi_asi_loader {
    fs::path directory;
    HANDLE log = INVALID_HANDLE_VALUE;
    ~shvi_asi_loader() { if (log != INVALID_HANDLE_VALUE) CloseHandle(log); }
    std::list<Plugin> plugins;
    bool log_error = false;
    bool closing = false;
};

namespace {
// Loader operations may call into plugins; never mutate this list reentrantly.
struct LoaderScope {
    shvi_context& context;
    explicit LoaderScope(shvi_context& ctx) : context(ctx) { ctx.managing_plugins = true; }
    ~LoaderScope() { context.managing_plugins = false; }
};

template<class Function>
shvi_status with_loader_guard(shvi_context* context, Function fn) noexcept {
    if (!context) return SHVI_INVALID_ARGUMENT;
    if (context->managing_plugins || context->ticking || context->dispatching) return SHVI_BUSY;
    LoaderScope guard(*context);
    try {
        return fn();
    } catch (const std::bad_alloc&) {
        return SHVI_OUT_OF_MEMORY;
    } catch (const fs::filesystem_error&) {
        return SHVI_IO_ERROR;
    } catch (...) {
        return SHVI_PLUGIN_LOAD_FAILED;
    }
}

void log_event(shvi_asi_loader& loader, const char* message, const char* file = nullptr,
               const char* failure = nullptr, shvi_status status = SHVI_OK, DWORD win32 = 0) noexcept {
    SYSTEMTIME now{};
    GetLocalTime(&now);
    char timestamp[32];
    std::snprintf(timestamp, sizeof(timestamp), "[%04u-%02u-%02u %02u:%02u:%02u] ",
        now.wYear, now.wMonth, now.wDay, now.wHour, now.wMinute, now.wSecond);
    try {
        std::string record(timestamp);
        record += message;
        if (file) {
            record += ' ';
            record += file;
        }
        if (failure || file) record += failure ? " [失败]" : " [成功]";
        record += '\n';
        if (failure) {
            record += timestamp;
            record += "失败原因：";
            record += failure;
            record += "（SDK 状态 " + std::to_string(status);
            if (win32) record += "，Windows 错误 " + std::to_string(win32);
            record += "）\n";
        }
        // Keep each result and its diagnostic together when hosts share the log.
        DWORD written = 0;
        if (!WriteFile(loader.log, record.data(), static_cast<DWORD>(record.size()), &written, nullptr) ||
            written != record.size()) loader.log_error = true;
    } catch (const std::bad_alloc&) {
        loader.log_error = true;
    }
}

void forget_callbacks(shvi_context& context, const Plugin& plugin) noexcept {
    auto& callbacks = context.registrations;
    callbacks.erase(std::remove_if(callbacks.begin(), callbacks.end(),
        [&](const tick_registration& entry) { return entry.plugin_owner == &plugin; }), callbacks.end());
}

int compare_filename(const std::wstring& left, const std::wstring& right) noexcept {
    return CompareStringOrdinal(left.c_str(), -1, right.c_str(), -1, TRUE);
}

bool has_extension(const fs::path& path, const wchar_t* extension) {
    return CompareStringOrdinal(path.extension().c_str(), -1, extension, -1, TRUE) == CSTR_EQUAL;
}

bool same_file(const fs::path& left, const fs::path& right) {
    if (left.native() == right.native()) return true;
    std::error_code ec;
    return fs::equivalent(left, right, ec);
}

// Retain the record on release failure so a later close can retry FreeLibrary.
bool release_module(shvi_asi_loader& loader, Plugin& plugin) noexcept {
    if (plugin.module && !FreeLibrary(plugin.module)) {
        const auto error = GetLastError();
        log_event(loader, "卸载", plugin.filename.c_str(), "Windows 无法释放插件模块", SHVI_IO_ERROR, error);
        return false;
    }
    plugin.module = nullptr;
    return true;
}

shvi_status load_plugin(shvi_context& context, const fs::path& file,
                        void** module, void** state, bool& added) {
    auto& loader = *context.asi;
    const auto path = (loader.directory / file).lexically_normal();
    const auto filename = path.filename().u8string();
    added = false;
    if (!has_extension(path, L".asi") && !has_extension(path, L".dll")) {
        log_event(loader, "加载", filename.c_str(), "不支持此文件扩展名", SHVI_INVALID_ARGUMENT);
        return SHVI_INVALID_ARGUMENT;
    }
    for (const auto& plugin : loader.plugins) {
        if (same_file(plugin.path, path)) {
            if (!plugin.started) return SHVI_BUSY;
            if (module) *module = plugin.module;
            if (state) *state = plugin.state;
            return SHVI_OK;
        }
    }

    // Allocate all tracking storage before invoking module or plugin code.
    loader.plugins.push_back({path, filename});
    auto& plugin = loader.plugins.back();
    plugin_owner_scope owner(context, &plugin);
    auto fail = [&](shvi_status status, const char* reason, DWORD error = 0) {
        log_event(loader, "加载", filename.c_str(), reason, status, error);
        forget_callbacks(context, plugin);
        if (release_module(loader, plugin)) loader.plugins.pop_back();
        return status;
    };
    plugin.module = LoadLibraryExW(path.c_str(), nullptr,
        LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
    if (!plugin.module) {
        const auto error = GetLastError();
        const char* reason = error == ERROR_BAD_EXE_FORMAT ? "文件不是有效的 Windows x64 动态库" : "Windows 无法加载插件或其依赖库";
        return fail(SHVI_PLUGIN_LOAD_FAILED, reason, error);
    }

    const auto version = reinterpret_cast<Version>(GetProcAddress(plugin.module, "shvi_plugin_abi_version"));
    if (!version) return fail(SHVI_PLUGIN_LOAD_FAILED, "缺少插件导出 shvi_plugin_abi_version", GetLastError());
    const auto start = reinterpret_cast<Start>(GetProcAddress(plugin.module, "shvi_plugin_start"));
    if (!start) return fail(SHVI_PLUGIN_LOAD_FAILED, "缺少插件导出 shvi_plugin_start", GetLastError());
    plugin.stop = reinterpret_cast<Stop>(GetProcAddress(plugin.module, "shvi_plugin_stop"));
    if (!plugin.stop) return fail(SHVI_PLUGIN_LOAD_FAILED, "缺少插件导出 shvi_plugin_stop", GetLastError());
    try {
        if (version() != SHVI_ABI_VERSION) return fail(SHVI_ABI_MISMATCH, "插件 ABI 版本不匹配");
        const auto status = start(&context, &plugin.state);
        if (status != SHVI_OK) return fail(status, "插件启动函数返回错误");
        plugin.started = true;
    } catch (...) {
        // Exit the handler before unloading the module that owns its exception.
    }
    if (!plugin.started) return fail(SHVI_CALLBACK_EXCEPTION, "插件初始化时抛出异常");
    added = true;
    if (module) *module = plugin.module;
    if (state) *state = plugin.state;
    log_event(loader, "加载", filename.c_str());
    return SHVI_OK;
}
}

shvi_status SHVI_CALL shvi_asi_open(shvi_context* context, const wchar_t* directory) noexcept {
    if (!directory || !*directory) return SHVI_INVALID_ARGUMENT;
    return with_loader_guard(context, [&]() -> shvi_status {
        if (context->asi) return SHVI_BUSY;
        auto loader = std::make_unique<shvi_asi_loader>();
        loader->directory = fs::canonical(directory);
        loader->log = CreateFileW((loader->directory / L"asi.log").c_str(), FILE_APPEND_DATA,
            FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (loader->log == INVALID_HANDLE_VALUE) return SHVI_IO_ERROR;
        log_event(*loader, "ASI 加载器已启动");
        if (loader->log_error) return SHVI_IO_ERROR;
        context->asi = loader.release();
        return SHVI_OK;
    });
}

shvi_status SHVI_CALL shvi_asi_load(shvi_context* context, const wchar_t* file,
                                    void** module, void** state) noexcept {
    if (module) *module = nullptr;
    if (state) *state = nullptr;
    if (!file || !*file || (module && module == state)) return SHVI_INVALID_ARGUMENT;
    return with_loader_guard(context, [&]() -> shvi_status {
        if (!context->asi) return SHVI_INVALID_ARGUMENT;
        if (context->asi->closing) return SHVI_BUSY;
        bool added = false;
        return load_plugin(*context, file, module, state, added);
    });
}

shvi_status SHVI_CALL shvi_asi_scan(shvi_context* context, uint32_t* newly_loaded, uint32_t* failed) noexcept {
    if (newly_loaded) *newly_loaded = 0;
    if (failed) *failed = 0;
    if (newly_loaded && newly_loaded == failed) return SHVI_INVALID_ARGUMENT;
    return with_loader_guard(context, [&]() -> shvi_status {
        if (!context->asi) return SHVI_INVALID_ARGUMENT;
        auto& loader = *context->asi;
        if (loader.closing) return SHVI_BUSY;
        std::vector<fs::path> candidates;
        try {
            for (const auto& entry : fs::directory_iterator(loader.directory)) {
                if (has_extension(entry.path(), L".asi") && entry.is_regular_file())
                    candidates.push_back(entry.path().filename());
            }
        } catch (const fs::filesystem_error& error) {
            log_event(loader, "扫描插件目录", nullptr, "无法读取插件目录", SHVI_IO_ERROR, error.code().value());
            return SHVI_IO_ERROR;
        }
        std::sort(candidates.begin(), candidates.end(), [](const fs::path& left, const fs::path& right) {
            const auto cmp = compare_filename(left.native(), right.native());
            return cmp == CSTR_EQUAL ? left.native() < right.native() : cmp == CSTR_LESS_THAN;
        });
        for (const auto& path : candidates) {
            bool added = false;
            const auto status = load_plugin(*context, path, nullptr, nullptr, added);
            if (added && newly_loaded) ++*newly_loaded;
            if (status != SHVI_OK && failed) ++*failed;
        }
        return loader.log_error ? SHVI_IO_ERROR : SHVI_OK;
    });
}

shvi_status SHVI_CALL shvi_asi_close(shvi_context* context) noexcept {
    return with_loader_guard(context, [&]() -> shvi_status {
        if (!context->asi) return SHVI_OK;
        auto& loader = *context->asi;
        loader.closing = true;
        while (!loader.plugins.empty()) {
            auto& plugin = loader.plugins.back();
            plugin_owner_scope owner(*context, &plugin);
            if (plugin.started) {
                shvi_status status;
                try {
                    status = plugin.stop(plugin.state);
                } catch (...) {
                    status = SHVI_CALLBACK_EXCEPTION;
                }
                if (status != SHVI_OK) {
                    log_event(loader, "停止", plugin.filename.c_str(), "插件停止函数执行失败", status);
                    return status;
                }
                plugin.started = false;
                plugin.state = nullptr;
            }
            forget_callbacks(*context, plugin);
            if (!release_module(loader, plugin)) return SHVI_IO_ERROR;
            log_event(loader, "卸载", plugin.filename.c_str());
            loader.plugins.pop_back();
        }
        log_event(loader, "ASI 加载器已关闭");
        const auto status = loader.log_error ? SHVI_IO_ERROR : SHVI_OK;
        delete context->asi;
        context->asi = nullptr;
        return status;
    });
}
