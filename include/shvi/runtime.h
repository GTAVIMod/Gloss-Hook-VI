#ifndef SHVI_RUNTIME_H
#define SHVI_RUNTIME_H

#include <stdint.h>

#if defined(_WIN32)
#define SHVI_CALL __cdecl
#if defined(SHVI_BUILD_RUNTIME)
#define SHVI_API __declspec(dllexport)
#else
#define SHVI_API __declspec(dllimport)
#endif
#else
#define SHVI_CALL
#define SHVI_API
#endif

#ifdef __cplusplus
#define SHVI_NOEXCEPT noexcept
extern "C"
{
#else
#define SHVI_NOEXCEPT
#endif

#define SHVI_ABI_VERSION 1u

    typedef struct shvi_context shvi_context;
    typedef int32_t shvi_status;
    typedef uint64_t shvi_tick_id;

    enum
    {
        SHVI_OK = 0,
        SHVI_INVALID_ARGUMENT = -1,
        SHVI_ABI_MISMATCH = -2,
        SHVI_OUT_OF_MEMORY = -3,
        SHVI_NOT_FOUND = -4,
        SHVI_BUSY = -5,
        SHVI_CALLBACK_EXCEPTION = -6,
        SHVI_ID_EXHAUSTED = -7,
        SHVI_IO_ERROR = -8,
        SHVI_PLUGIN_LOAD_FAILED = -9
    };

    /* Scripts and hosts agree on stable operation IDs and argument meanings.
     * A dispatch is synchronous. The argument array is borrowed for the call and
     * may be NULL when argument_count is zero. out_result points to writable storage
     * initialized to zero. A host may return positive application-specific statuses.
     */
    typedef shvi_status(SHVI_CALL *shvi_native_dispatch_fn)(
        void *user_data, uint64_t operation_id, const uint64_t *arguments,
        uint32_t argument_count, uint64_t *out_result);

    typedef struct shvi_host_api
    {
        uint32_t struct_size;
        uint32_t abi_version;
        shvi_native_dispatch_fn dispatch_native;
        void *user_data;
    } shvi_host_api;

    typedef void(SHVI_CALL *shvi_tick_fn)(shvi_context *context, void *user_data);

    /* Define SHVI_BUILD_RUNTIME only when building the runtime DLL.
     * Each context belongs to the thread that created it. Use every API and callback
     * for that context on that thread. The runtime performs no synchronization or
     * thread checks. Different contexts have independent state.
     *
     * Pass live context handles and valid pointers for the declared inputs and
     * outputs. The runtime borrows user_data and callback code. Keep them valid
     * through their last invocation and keep the runtime loaded through destruction.
     */

    /* Set struct_size to sizeof(shvi_host_api) and abi_version to SHVI_ABI_VERSION.
     * The runtime copies the required fields and accepts a larger table for the same
     * version. A short table or a different version returns SHVI_ABI_MISMATCH.
     * dispatch_native and out_context are required. A supplied output is cleared
     * on failure.
     */
    SHVI_API shvi_status SHVI_CALL shvi_context_create(
        const shvi_host_api *host_api, shvi_context **out_context) SHVI_NOEXCEPT;

    /* Closes the ASI loader, discards registrations, then releases the context.
     * During a tick, native dispatch or loader operation returns SHVI_BUSY.
     * On any error the context stays valid. Discard it after successful destruction.
     */
    SHVI_API shvi_status SHVI_CALL shvi_context_destroy(shvi_context *context) SHVI_NOEXCEPT;

    /* Calls callbacks in registration order. Additions take effect next tick and
     * removals take effect immediately, including self-removal. A C++ exception
     * from a callback is caught, remaining callbacks run, and the tick returns
     * SHVI_CALLBACK_EXCEPTION. Ticking during another tick, native dispatch or
     * plugin loader operation on the same context returns SHVI_BUSY.
     */
    SHVI_API shvi_status SHVI_CALL shvi_context_tick(shvi_context *context) SHVI_NOEXCEPT;

    /* Register and unregister may be called from either type of callback. IDs are
     * context-local, nonzero, and never reused. The callback and output are required.
     * A supplied output is set to zero on failure.
     */
    SHVI_API shvi_status SHVI_CALL shvi_register_tick(
        shvi_context *context, shvi_tick_fn callback, void *user_data,
        shvi_tick_id *out_id) SHVI_NOEXCEPT;

    /* A zero ID is invalid. An unknown or previously removed ID returns
     * SHVI_NOT_FOUND. After self-removal, user code is still running until it returns.
     */
    SHVI_API shvi_status SHVI_CALL shvi_unregister_tick(
        shvi_context *context, shvi_tick_id id) SHVI_NOEXCEPT;

    /* Forwards to the host callback. Allowed during a tick. A nested native dispatch
     * on the same context returns SHVI_BUSY. A host exception becomes
     * SHVI_CALLBACK_EXCEPTION. Host statuses pass through unchanged. An optional
     * out_result is written only on SHVI_OK.
     */
    SHVI_API shvi_status SHVI_CALL shvi_invoke_native(
        shvi_context *context, uint64_t operation_id, const uint64_t *arguments,
        uint32_t argument_count, uint64_t *out_result) SHVI_NOEXCEPT;

#ifdef __cplusplus
}
#endif

#endif
