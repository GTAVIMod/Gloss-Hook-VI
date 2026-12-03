#pragma once

#include "shvi/game_native.h"
#include <vector>

struct shvi_asi_loader;

struct tick_registration {
    shvi_tick_id id;
    shvi_tick_fn callback;
    void* user_data;
    const void* plugin_owner;
};

struct shvi_context {
    shvi_native_dispatch_fn dispatch_native;
    void* host_user_data;
    std::vector<tick_registration> registrations{};
    shvi_tick_id last_id = 0;
    bool ticking = false;
    bool dispatching = false;
    shvi_game_native_api game_natives{};
    shvi_asi_loader* asi = nullptr;
    bool managing_plugins = false;
    const void* plugin_owner = nullptr;
};

struct plugin_owner_scope {
    shvi_context& context;
    const void* previous;
    plugin_owner_scope(shvi_context& ctx, const void* owner) noexcept
        : context(ctx), previous(ctx.plugin_owner) { ctx.plugin_owner = owner; }
    ~plugin_owner_scope() { context.plugin_owner = previous; }
};
