#ifndef SHVI_GAME_NATIVE_H
#define SHVI_GAME_NATIVE_H

#include "shvi/runtime.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define SHVI_GAME_NATIVE_ABI_VERSION 1u

    /* Synchronous call on the context's owner thread. Counts are numbers of 64-bit
     * VM cells. Zero-length arrays may be NULL. The runtime zeroes the result cells
     * before calling the backend. A backend must check the expected shape for the
     * hash and write all requested result cells before reporting SHVI_OK. */
    typedef shvi_status(SHVI_CALL *shvi_game_native_dispatch_fn)(
        void *user_data, uint64_t hash, const uint64_t *args, uint32_t argc,
        uint64_t *results, uint32_t retc);

    typedef struct shvi_game_native_api
    {
        uint32_t struct_size;
        uint32_t abi_version;
        /* Catalog key for the build identified by the host. Xbox uses the unsigned
         * PE timestamp. The host must verify the executable fingerprint separately. */
        uint64_t build_key;
        shvi_game_native_dispatch_fn dispatch;
        void *user_data;
    } shvi_game_native_api;

    /* Copies both API tables. Use shvi_context_create for a package-only host. */
    SHVI_API shvi_status SHVI_CALL shvi_context_create_with_natives(
        const shvi_host_api *host, const shvi_game_native_api *natives,
        shvi_context **out_context) SHVI_NOEXCEPT;

    /* A missing backend returns SHVI_NOT_FOUND. A catalog mismatch returns
     * SHVI_ABI_MISMATCH before the backend is called. The SDK publishes the result
     * cells to the caller only on SHVI_OK. Nested dispatch returns SHVI_BUSY. */
    SHVI_API shvi_status SHVI_CALL shvi_invoke_game_native(
        shvi_context *context, uint64_t build_key, uint64_t hash,
        const uint64_t *args, uint32_t argc, uint64_t *results, uint32_t retc) SHVI_NOEXCEPT;

#ifdef __cplusplus
}
#endif
#endif
