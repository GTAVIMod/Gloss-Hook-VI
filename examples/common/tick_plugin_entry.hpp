#pragma once

#include "shvi/plugin.hpp"

#include <memory>
#include <new>

namespace sample {

template <class Plugin>
shvi_status start_tick_plugin(shvi_context *context, void **state) noexcept
{
    if (!state)
        return SHVI_INVALID_ARGUMENT;
    *state = nullptr;
    if (!context)
        return SHVI_INVALID_ARGUMENT;

    try
    {
        auto plugin = std::make_unique<Plugin>(*context);
        const auto status = plugin->start();
        if (status == SHVI_OK)
            *state = plugin.release();
        return status;
    }
    catch (const std::bad_alloc &)
    {
        return SHVI_OUT_OF_MEMORY;
    }
}

template <class Plugin>
shvi_status stop_tick_plugin(void *state) noexcept
{
    if (!state)
        return SHVI_INVALID_ARGUMENT;
    std::unique_ptr<Plugin> plugin{static_cast<Plugin *>(state)};
    const auto status = plugin->stop();
    if (status != SHVI_OK)
        plugin.release(); // The host can retry with the same handle.
    return status;
}

} // namespace sample
