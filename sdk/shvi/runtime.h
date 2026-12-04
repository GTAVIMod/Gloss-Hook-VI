#ifndef SHVI_RUNTIME_H
#define SHVI_RUNTIME_H

#include <stddef.h>
#include <stdint.h>

#define SHVI_ABI_VERSION 1u
#define SHVI_CALL __cdecl

#ifdef SHVI_BUILD_RUNTIME
#define SHVI_RUNTIME_API __declspec(dllexport)
#else
#define SHVI_RUNTIME_API __declspec(dllimport)
#endif

#ifdef __cplusplus
extern "C" {
#define SHVI_NOEXCEPT noexcept
#else
#define SHVI_NOEXCEPT
#endif

/* Stable open return values. */
enum shvi_open_status {
    SHVI_OPEN_OK = 0,
    SHVI_OPEN_INVALID_ARGUMENT = -1,
    SHVI_OPEN_ABI_MISMATCH = -2,
    SHVI_OPEN_BUSY = -3,
    SHVI_OPEN_MANIFEST_ERROR = -4,
    SHVI_OPEN_UNSUPPORTED_BUILD = -5,
    SHVI_OPEN_EXECUTABLE_IO_ERROR = -6,
    SHVI_OPEN_PLUGIN_LOAD_FAILED = -7,
    SHVI_OPEN_PLUGIN_ABI_MISMATCH = -8,
    SHVI_OPEN_PLUGIN_START_FAILED = -9,
    SHVI_OPEN_INTERNAL_ERROR = -10,
    SHVI_OPEN_PLUGIN_DIRECTORY_ERROR = -11
};

enum shvi_snapshot_state {
    SHVI_SNAPSHOT_VALID = 0,
    SHVI_SNAPSHOT_NO_PLAYER = 1,
    SHVI_SNAPSHOT_UNAVAILABLE = 2
};

typedef struct shvi_coordinates_hud_sample {
    int32_t state;
    float x, y, z;
} shvi_coordinates_hud_sample;

/* Copy the sample before returning. Null removes the line. The host keeps
 * its sink alive until close returns. Callbacks are serialized and must not
 * reenter the runtime. */
typedef void (SHVI_CALL *shvi_coordinates_hud_fn)(const shvi_coordinates_hud_sample* sample);

/* The host calls these exports outside DllMain. Close before unloading the DLL.
 * Paths are UTF-16. game_exe identifies the executable whose bytes are verified.
 * plugin_path explicitly identifies one trusted ASI. log_dir is caller-selected.
 * There is one active session per DLL. A second open returns SHVI_OPEN_BUSY.
 */
SHVI_RUNTIME_API int32_t SHVI_CALL shvi_open(uint32_t abi, const wchar_t* game_exe,
    const wchar_t* plugin_path, const wchar_t* log_dir) SHVI_NOEXCEPT;

/* Additive ABI v1 entry. Plugins without the optional HUD export run normally. */
SHVI_RUNTIME_API int32_t SHVI_CALL shvi_open_with_coordinates_hud(uint32_t abi, const wchar_t* game_exe,
    const wchar_t* plugin_path, const wchar_t* log_dir, shvi_coordinates_hud_fn sink) SHVI_NOEXCEPT;

/* Receives the filename including its extension and an shvi_open_status.
 * The filename is borrowed for this synchronous callback. Do not reenter the runtime. */
typedef void (SHVI_CALL *shvi_plugin_report_fn)(const wchar_t* plugin_name, int32_t status);

/* Additive ABI v1 entry. Opens one session for the trusted direct children of
 * plugins_dir whose filenames end in .asi, ignoring case. Candidates are
 * processed in case-insensitive ordinal filename order, with ordinal case-sensitive
 * ties. A missing or empty directory, or all candidates failing, leaves an active
 * session. Call GetLastError immediately after SHVI_OPEN_PLUGIN_DIRECTORY_ERROR
 * for the directory's Win32 error.
 *
 * The optional report is called once per candidate during open, in processing
 * order. Plugin failures are reported individually. The optional HUD sink is
 * shared by plugins that provide the HUD start export. Updates run in startup
 * order. If an update callback fails, that plugin skips future updates and is
 * stopped at close.
 */
SHVI_RUNTIME_API int32_t SHVI_CALL shvi_open_directory(uint32_t abi, const wchar_t* game_exe,
    const wchar_t* plugins_dir, const wchar_t* log_dir, shvi_coordinates_hud_fn sink,
    shvi_plugin_report_fn report) SHVI_NOEXCEPT;

/* The first sequence in a session can be any uint64_t. Later sequences must
 * increase strictly. Unknown states and non-finite valid coordinates become
 * unavailable. Updates before open or after close are ignored.
 */
SHVI_RUNTIME_API void SHVI_CALL shvi_update(uint64_t update_seq, int32_t state,
    int32_t ped, float x, float y, float z) SHVI_NOEXCEPT;

/* Idempotent. Waits for an in-flight callback and stops and unloads plugins in
 * reverse startup order. */
SHVI_RUNTIME_API void SHVI_CALL shvi_close(void) SHVI_NOEXCEPT;

#ifdef __cplusplus
}
#endif
#endif
