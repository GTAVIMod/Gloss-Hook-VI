#ifndef SHVI_OVERLAY_H
#define SHVI_OVERLAY_H

#include "shvi/plugin.h"

#ifdef __cplusplus
extern "C" {
#endif

/* One opaque RGBA8 panel in back-buffer pixels. The pointer and row data are
 * borrowed only for the synchronous sink call. A revision identifies unchanged
 * pixels in the same session. x/y may change independently of the pixels. */
typedef struct shvi_overlay_image {
    uint32_t x, y, width, height, stride;
    uint64_t revision;
    const uint8_t* rgba;
} shvi_overlay_image;

typedef void (SHVI_CALL *shvi_overlay_sink_fn)(void* user, const shvi_overlay_image* image);
typedef void (SHVI_CALL *shvi_plugin_render_overlay_fn)(void* context, uint32_t viewport_width,
    uint32_t viewport_height, shvi_overlay_sink_fn sink, void* user);

/* Optional plugin export. Supply an image only when visible. The runtime calls
 * these providers in startup order and delivers the first visible image. */
SHVI_PLUGIN_API void SHVI_CALL shvi_plugin_render_overlay(void* context, uint32_t viewport_width,
    uint32_t viewport_height, shvi_overlay_sink_fn sink, void* user);

/* Call on the host presentation path. At most one sink call for this frame.
 * No call means hide the panel. The sink must not reenter the runtime. */
SHVI_RUNTIME_API void SHVI_CALL shvi_render_overlay(uint32_t viewport_width, uint32_t viewport_height,
    shvi_overlay_sink_fn sink, void* user) SHVI_NOEXCEPT;

#ifdef __cplusplus
}
static_assert(sizeof(shvi_overlay_image) == 40 && offsetof(shvi_overlay_image, revision) == 24
    && offsetof(shvi_overlay_image, rgba) == 32);
#endif
#endif
