#ifndef SHVI_PLUGIN_H
#define SHVI_PLUGIN_H

#include "shvi/runtime.h"

#define SHVI_PLUGIN_ABI_VERSION 1u

#ifdef SHVI_BUILD_PLUGIN
#define SHVI_PLUGIN_API __declspec(dllexport)
#else
#define SHVI_PLUGIN_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct shvi_snapshot {
    uint64_t update_seq;
    int32_t state;
    int32_t ped;
    float x;
    float y;
    float z;
    uint32_t reserved;
} shvi_snapshot;

typedef struct shvi_plugin_start_info {
    uint32_t struct_size;
    uint32_t abi_version;
    const char* session;
    const char* build;
    const wchar_t* log_dir;
} shvi_plugin_start_info;

/* Callbacks run synchronously and are serialized. Borrowed inputs are valid
 * for their callback only. start returns zero on success. A non-null context
 * published by start transfers cleanup to stop, even on startup failure.
 * The host API is non-reentrant. Plugins must finish their own work before stop
 * returns. Keep DllMain free of plugin lifecycle work.
 */
typedef int32_t (SHVI_CALL *shvi_plugin_start_fn)(const shvi_plugin_start_info* info, void** context);
/* Optional export named shvi_plugin_start_with_coordinates_hud. It replaces
 * start only when the host supplies a sink. The v1 tables retain their size. */
typedef int32_t (SHVI_CALL *shvi_plugin_start_hud_fn)(const shvi_plugin_start_info* info, void** context,
    shvi_coordinates_hud_fn sink);
typedef void (SHVI_CALL *shvi_plugin_update_fn)(void* context, const shvi_snapshot* snapshot);
typedef void (SHVI_CALL *shvi_plugin_stop_fn)(void* context);

typedef struct shvi_plugin_api {
    uint32_t struct_size;
    uint32_t abi_version;
    shvi_plugin_start_fn start;
    shvi_plugin_update_fn update;
    shvi_plugin_stop_fn stop;
} shvi_plugin_api;

/* The runtime passes storage for one v1 table. Return zero and fill the table
 * when the requested ABI is supported. All three callbacks are required.
 */
typedef int32_t (SHVI_CALL *shvi_plugin_get_api_fn)(uint32_t abi, shvi_plugin_api* api);
SHVI_PLUGIN_API int32_t SHVI_CALL shvi_plugin_get_api(uint32_t abi, shvi_plugin_api* api);

#ifdef __cplusplus
}
static_assert(sizeof(shvi_snapshot) == 32);
static_assert(sizeof(shvi_plugin_start_info) == 32);
static_assert(sizeof(shvi_plugin_api) == 32);
#endif
#endif
