#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

#include <windows.h>

#include "shvi/plugin.h"

#include <cstdint>
#include <filesystem>
#include <new>
#include <string>

#ifndef SHVI_QA_PLUGIN_ID
#define SHVI_QA_PLUGIN_ID "fixture"
#endif

#ifndef SHVI_QA_START_STATUS
#define SHVI_QA_START_STATUS 0
#endif

#ifndef SHVI_QA_BAD_API_TABLE
#define SHVI_QA_BAD_API_TABLE 0
#endif

namespace {

namespace fs = std::filesystem;

struct FixtureContext {
    fs::path events_file;
};

void append_event(const fs::path& path, const std::string& event) noexcept
{
    HANDLE file = CreateFileW(path.c_str(), FILE_APPEND_DATA,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_ALWAYS,
        FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return;
    }

    DWORD written = 0;
    WriteFile(file, event.data(), static_cast<DWORD>(event.size()), &written, nullptr);
    CloseHandle(file);
}

int32_t SHVI_CALL start(const shvi_plugin_start_info* info, void** context)
{
    if (!info || info->struct_size != sizeof(shvi_plugin_start_info) ||
        info->abi_version != SHVI_PLUGIN_ABI_VERSION || !info->log_dir || !context) {
        return -1;
    }

    auto* value = new (std::nothrow) FixtureContext{
        fs::path(info->log_dir) / L"plugin-directory.events"};
    if (!value) {
        return -2;
    }
    *context = value;

    try {
        append_event(value->events_file, std::string("start|") + SHVI_QA_PLUGIN_ID + "\n");
    } catch (...) {
        return -3;
    }
    return SHVI_QA_START_STATUS;
}

void SHVI_CALL update(void* context, const shvi_snapshot* snapshot)
{
    if (!context || !snapshot) {
        return;
    }
    auto& value = *static_cast<FixtureContext*>(context);
    try {
        append_event(value.events_file,
            std::string("update|") + SHVI_QA_PLUGIN_ID + "|" +
            std::to_string(snapshot->update_seq) + "|" + std::to_string(snapshot->state) + "\n");
    } catch (...) {
    }
}

void SHVI_CALL stop(void* context)
{
    auto* value = static_cast<FixtureContext*>(context);
    if (!value) {
        return;
    }
    try {
        append_event(value->events_file, std::string("stop|") + SHVI_QA_PLUGIN_ID + "\n");
    } catch (...) {
    }
    delete value;
}

} // namespace

extern "C" SHVI_PLUGIN_API int32_t SHVI_CALL shvi_plugin_get_api(
    uint32_t abi, shvi_plugin_api* api)
{
    if (!api || abi != SHVI_PLUGIN_ABI_VERSION) {
        return -1;
    }
    *api = {sizeof(shvi_plugin_api), SHVI_PLUGIN_ABI_VERSION, start, update, stop};
#if SHVI_QA_BAD_API_TABLE
    api->struct_size = 0;
#endif
    return 0;
}
