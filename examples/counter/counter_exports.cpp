#include "counter.hpp"
#include "shvi/plugin.h"
#include "../common/tick_plugin_entry.hpp"

using CounterPlugin = shvi::TickPlugin<sample::Counter>;

SHVI_PLUGIN_API std::uint32_t SHVI_CALL shvi_plugin_abi_version() noexcept
{
    return SHVI_ABI_VERSION;
}

SHVI_PLUGIN_API shvi_status SHVI_CALL shvi_plugin_start(shvi_context *context, void **state) noexcept
{
    return sample::start_tick_plugin<CounterPlugin>(context, state);
}

SHVI_PLUGIN_API shvi_status SHVI_CALL shvi_plugin_stop(void *state) noexcept
{
    return sample::stop_tick_plugin<CounterPlugin>(state);
}

extern "C" SHVI_PLUGIN_API shvi_status SHVI_CALL shvi_counter_start(shvi_context *context, void **state) noexcept
{
    return shvi_plugin_start(context, state);
}

extern "C" SHVI_PLUGIN_API shvi_status SHVI_CALL shvi_counter_stop(void *state) noexcept
{
    return shvi_plugin_stop(state);
}

extern "C" SHVI_PLUGIN_API shvi_status SHVI_CALL shvi_counter_read(
    const void *state, std::uint64_t *queries, std::uint64_t *archive_size) noexcept
{
    if (!state || !queries || !archive_size || queries == archive_size)
        return SHVI_INVALID_ARGUMENT;
    const auto &snapshot = static_cast<const CounterPlugin *>(state)->script().snapshot();
    *queries = snapshot.queries;
    *archive_size = snapshot.archive_size;
    return SHVI_OK;
}

extern "C" SHVI_PLUGIN_API shvi_status SHVI_CALL shvi_counter_read_present_token(
    const void *state, std::uint64_t *token) noexcept
{
    if (!state || !token)
        return SHVI_INVALID_ARGUMENT;
    const auto value = static_cast<const CounterPlugin *>(state)->script().snapshot().present_token;
    if (!value)
        return SHVI_NOT_FOUND;
    *token = *value;
    return SHVI_OK;
}
