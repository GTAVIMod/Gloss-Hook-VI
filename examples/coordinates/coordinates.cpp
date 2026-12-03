#include <natives.h>
#include "shvi/hud.h"
#include "shvi/plugin.h"
#include "../common/tick_plugin_entry.hpp"

#include <cmath>
#include <cstdio>

namespace {

struct Coordinates {
    void on_tick(const shvi::Tick& tick) noexcept {
        using namespace shvi::natives;
        auto* context = &tick.context();
        Ped player{};
        bool exists = false;
        Vector3 position{};
        if (PLAYER::PLAYER_PED_ID(context, player) != SHVI_OK || !tick.active()) return;
        if (ENTITY::DOES_ENTITY_EXIST(context, player, exists) != SHVI_OK || !exists || !tick.active()) return;
        if (ENTITY::GET_ENTITY_COORDS(context, player, true, position) != SHVI_OK || !tick.active()) return;
        if (!std::isfinite(position.x) || !std::isfinite(position.y) || !std::isfinite(position.z)) return;

        char text[SHVI_HUD_TEXT_MAX_BYTES];
        const int length = std::snprintf(text, sizeof(text), "X %.2f   Y %.2f   Z %.2f",
                                         position.x, position.y, position.z);
        if (length > 0 && static_cast<std::size_t>(length) < sizeof(text))
            shvi_draw_bottom_right_text(context, text, static_cast<uint32_t>(length));
    }
};

using Plugin = shvi::TickPlugin<Coordinates>;

} // namespace

SHVI_PLUGIN_API uint32_t SHVI_CALL shvi_plugin_abi_version() noexcept {
    return SHVI_ABI_VERSION;
}

SHVI_PLUGIN_API shvi_status SHVI_CALL shvi_plugin_start(shvi_context* context, void** state) noexcept {
    return sample::start_tick_plugin<Plugin>(context, state);
}

SHVI_PLUGIN_API shvi_status SHVI_CALL shvi_plugin_stop(void* state) noexcept {
    return sample::stop_tick_plugin<Plugin>(state);
}
