#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "shvi/asi_loader.h"
#include "shvi/plugin.h"

namespace {
bool mode_is(wchar_t expected) {
    wchar_t value[2]{};
    return GetEnvironmentVariableW(L"SHVI_TEST_PLUGIN_MODE", value, 2) == 1 && value[0] == expected;
}
void SHVI_CALL child(shvi_context*, void*) {}
void SHVI_CALL parent(shvi_context* ctx, void*) {
    shvi_tick_id id{};
    shvi_register_tick(ctx, child, nullptr, &id);
}
}

SHVI_PLUGIN_API uint32_t SHVI_CALL shvi_plugin_abi_version() noexcept {
    return mode_is(L'V') ? SHVI_ABI_VERSION + 1 : SHVI_ABI_VERSION;
}
SHVI_PLUGIN_API shvi_status SHVI_CALL shvi_plugin_start(shvi_context* ctx, void** state) noexcept {
    *state = nullptr;
    if (shvi_asi_close(ctx) != SHVI_BUSY || shvi_context_tick(ctx) != SHVI_BUSY) return SHVI_INVALID_ARGUMENT;
    shvi_tick_id id{};
    const auto status = shvi_register_tick(ctx, parent, nullptr, &id);
    if (status != SHVI_OK) return status;
    // Deliberately leave the registration behind on failure and on normal stop.
    return mode_is(L'F') ? SHVI_PLUGIN_LOAD_FAILED : SHVI_OK;
}
SHVI_PLUGIN_API shvi_status SHVI_CALL shvi_plugin_stop(void*) noexcept {
    return mode_is(L'R') ? SHVI_BUSY : SHVI_OK;
}
