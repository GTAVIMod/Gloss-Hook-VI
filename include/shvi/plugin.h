#ifndef SHVI_PLUGIN_H
#define SHVI_PLUGIN_H

#include "shvi/runtime.h"

#if defined(_WIN32) && defined(SHVI_BUILD_PLUGIN)
#define SHVI_PLUGIN_API __declspec(dllexport)
#else
#define SHVI_PLUGIN_API
#endif

#ifdef __cplusplus
extern "C"
{
#endif

    /* Entry points for a plugin loaded by a cooperating host, all on the context's
     * owner thread. A successful start may return a null state for stateless plugins.
     * On failure start releases its own resources and registrations. After a
     * successful start the host calls stop before destroying the context. Stop
     * releases all registrations and plugin-owned state on success. On error
     * the module stays loaded and the same state must remain valid for retry. */
    SHVI_PLUGIN_API uint32_t SHVI_CALL shvi_plugin_abi_version(void) SHVI_NOEXCEPT;
    SHVI_PLUGIN_API shvi_status SHVI_CALL shvi_plugin_start(
        shvi_context *context, void **out_state) SHVI_NOEXCEPT;
    SHVI_PLUGIN_API shvi_status SHVI_CALL shvi_plugin_stop(void *state) SHVI_NOEXCEPT;

#ifdef __cplusplus
}
#endif
#endif
