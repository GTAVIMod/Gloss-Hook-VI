#ifndef SHVI_HUD_H
#define SHVI_HUD_H

#include "shvi/runtime.h"

/* One line for the current HUD frame, anchored inside the lower-right safe area.
 * The host receives two uint64_t arguments: a borrowed in-process UTF-8 address
 * and its byte length (1..256, excluding any terminator). Consume synchronously.
 * Return SHVI_NOT_FOUND if no HUD renderer is available. No result payload. */
#define SHVI_OP_HUD_BOTTOM_RIGHT_TEXT UINT64_C(3)
#define SHVI_HUD_TEXT_MAX_BYTES 256u

static inline shvi_status shvi_draw_bottom_right_text(shvi_context *context, const char *text,
                                                       uint32_t length) SHVI_NOEXCEPT
{
    if (!text || !length || length > SHVI_HUD_TEXT_MAX_BYTES)
        return SHVI_INVALID_ARGUMENT;
    const uint64_t args[] = {(uint64_t)(uintptr_t)text, length};
    return shvi_invoke_native(context, SHVI_OP_HUD_BOTTOM_RIGHT_TEXT, args, 2, 0);
}

#endif
