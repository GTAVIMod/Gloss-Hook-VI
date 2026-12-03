#ifndef SHVI_ASI_LOADER_H
#define SHVI_ASI_LOADER_H

#include <stddef.h>
#include "shvi/runtime.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Owner-thread API. Open appends a session to directory/asi.log (UTF-8).
 * Call from normal host code after context creation, outside loader callbacks. */
SHVI_API shvi_status SHVI_CALL shvi_asi_open(
    shvi_context* context, const wchar_t* directory) SHVI_NOEXCEPT;

/* An absolute path selects that file. Relative paths resolve under the open
 * directory. Accepts .asi and .dll files implementing shvi/plugin.h. Repeating
 * a load of the same file returns its existing handles. Both outputs are
 * optional and borrowed until close or context destruction. */
SHVI_API shvi_status SHVI_CALL shvi_asi_load(
    shvi_context* context, const wchar_t* file, void** module, void** state) SHVI_NOEXCEPT;

/* Scans regular .asi files in the open directory in case-insensitive filename
 * order. Per-file errors are logged and counted, and scanning continues. On a
 * completed scan the return value is SHVI_OK even if some files failed. Both
 * outputs are optional. Successful previous loads are excluded from the counts. */
SHVI_API shvi_status SHVI_CALL shvi_asi_scan(
    shvi_context* context, uint32_t* newly_loaded, uint32_t* failed) SHVI_NOEXCEPT;

/* Stops plugins in reverse load order and unloads their libraries. Idempotent.
 * On stop failure the plugin remains loaded and close can be retried. */
SHVI_API shvi_status SHVI_CALL shvi_asi_close(shvi_context* context) SHVI_NOEXCEPT;

#ifdef __cplusplus
}
#endif
#endif
