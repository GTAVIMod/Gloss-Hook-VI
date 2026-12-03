#include "runtime_internal.hpp"
#include "shvi/asi_loader.h"

#include <algorithm>
#include <cstddef>
#include <limits>
#include <memory>
#include <new>
#include <vector>

namespace {

template <typename Function>
shvi_status dispatch_guarded(shvi_context& context, Function call) noexcept {
    if (context.dispatching) return SHVI_BUSY;
    context.dispatching = true;
    plugin_owner_scope host_owner(context, nullptr);
    shvi_status status;
    try {
        status = call();
    } catch (...) {
        status = SHVI_CALLBACK_EXCEPTION;
    }
    context.dispatching = false;
    return status;
}

}  // namespace

shvi_status SHVI_CALL shvi_context_create(
    const shvi_host_api* host_api, shvi_context** out_context) noexcept {
    if (out_context == nullptr) {
        return SHVI_INVALID_ARGUMENT;
    }
    *out_context = nullptr;
    if (host_api == nullptr) {
        return SHVI_INVALID_ARGUMENT;
    }
    if (host_api->struct_size < sizeof(shvi_host_api) ||
        host_api->abi_version != SHVI_ABI_VERSION) {
        return SHVI_ABI_MISMATCH;
    }
    if (host_api->dispatch_native == nullptr) {
        return SHVI_INVALID_ARGUMENT;
    }

    auto* context = new (std::nothrow) shvi_context{
        host_api->dispatch_native, host_api->user_data};
    if (context == nullptr) {
        return SHVI_OUT_OF_MEMORY;
    }
    *out_context = context;
    return SHVI_OK;
}

shvi_status SHVI_CALL shvi_context_destroy(shvi_context* context) noexcept {
    if (context == nullptr) {
        return SHVI_INVALID_ARGUMENT;
    }
    if (context->ticking || context->dispatching || context->managing_plugins) {
        return SHVI_BUSY;
    }
    const auto status = shvi_asi_close(context);
    if (status != SHVI_OK) return status;
    delete context;
    return SHVI_OK;
}

shvi_status SHVI_CALL shvi_context_tick(shvi_context* context) noexcept {
    if (context == nullptr) {
        return SHVI_INVALID_ARGUMENT;
    }
    if (context->ticking || context->dispatching || context->managing_plugins) {
        return SHVI_BUSY;
    }

    context->ticking = true;
    auto& registrations = context->registrations;
    const std::size_t initial_count = registrations.size();
    shvi_status status = SHVI_OK;
    for (std::size_t index = 0; index < initial_count; ++index) {
        // A callback may grow the vector and invalidate references into it.
        const tick_registration registration = registrations[index];
        if (registration.callback == nullptr) {
            continue;
        }
        plugin_owner_scope owner(*context, registration.plugin_owner);
        try {
            registration.callback(context, registration.user_data);
        } catch (...) {
            status = SHVI_CALLBACK_EXCEPTION;
        }
    }
    registrations.erase(std::remove_if(registrations.begin(), registrations.end(),
        [](const tick_registration& entry) { return entry.callback == nullptr; }),
        registrations.end());
    context->ticking = false;
    return status;
}

shvi_status SHVI_CALL shvi_register_tick(
    shvi_context* context, shvi_tick_fn callback, void* user_data,
    shvi_tick_id* out_id) noexcept {
    if (out_id == nullptr) {
        return SHVI_INVALID_ARGUMENT;
    }
    *out_id = 0;
    if (context == nullptr || callback == nullptr) {
        return SHVI_INVALID_ARGUMENT;
    }
    if (context->last_id == (std::numeric_limits<shvi_tick_id>::max)()) {
        return SHVI_ID_EXHAUSTED;
    }
    if (context->registrations.size() == context->registrations.max_size()) {
        return SHVI_OUT_OF_MEMORY;
    }

    const shvi_tick_id id = context->last_id + 1;
    try {
        context->registrations.push_back({id, callback, user_data, context->plugin_owner});
    } catch (const std::bad_alloc&) {
        return SHVI_OUT_OF_MEMORY;
    }
    context->last_id = id;
    *out_id = id;
    return SHVI_OK;
}

shvi_status SHVI_CALL shvi_unregister_tick(shvi_context* context, shvi_tick_id id) noexcept {
    if (context == nullptr || id == 0) {
        return SHVI_INVALID_ARGUMENT;
    }
    auto& registrations = context->registrations;
    const auto entry = std::find_if(registrations.begin(), registrations.end(),
        [id](const tick_registration& registration) {
            return registration.id == id && registration.callback != nullptr;
        });
    if (entry == registrations.end()) {
        return SHVI_NOT_FOUND;
    }
    if (context->ticking) {
        // Keep indices stable until the current tick finishes.
        entry->callback = nullptr;
    } else {
        registrations.erase(entry);
    }
    return SHVI_OK;
}

shvi_status SHVI_CALL shvi_invoke_native(
    shvi_context* context, uint64_t operation_id, const uint64_t* arguments,
    uint32_t argument_count, uint64_t* out_result) noexcept {
    if (context == nullptr || (arguments == nullptr && argument_count != 0)) {
        return SHVI_INVALID_ARGUMENT;
    }
    uint64_t result = 0;
    const auto status = dispatch_guarded(*context, [&] {
        return context->dispatch_native(context->host_user_data, operation_id,
                                        arguments, argument_count, &result);
    });
    if (status == SHVI_OK && out_result != nullptr) {
        *out_result = result;
    }
    return status;
}

shvi_status SHVI_CALL shvi_context_create_with_natives(
    const shvi_host_api* host, const shvi_game_native_api* natives,
    shvi_context** out_context) noexcept {
    if (!out_context) return SHVI_INVALID_ARGUMENT;
    *out_context = nullptr;
    if (!natives) return SHVI_INVALID_ARGUMENT;
    if (natives->struct_size < sizeof(shvi_game_native_api) ||
        natives->abi_version != SHVI_GAME_NATIVE_ABI_VERSION) return SHVI_ABI_MISMATCH;
    if (!natives->dispatch || !natives->build_key) return SHVI_INVALID_ARGUMENT;

    const auto status = shvi_context_create(host, out_context);
    if (status == SHVI_OK) (*out_context)->game_natives = *natives;
    return status;
}

shvi_status SHVI_CALL shvi_invoke_game_native(
    shvi_context* context, uint64_t build_key, uint64_t hash,
    const uint64_t* args, uint32_t argc, uint64_t* results, uint32_t retc) noexcept {
    if (!context || (!args && argc) || (!results && retc)) return SHVI_INVALID_ARGUMENT;
    return dispatch_guarded(*context, [&]() -> shvi_status {
        const auto& backend = context->game_natives;
        if (!backend.dispatch) return SHVI_NOT_FOUND;
        if (backend.build_key != build_key) return SHVI_ABI_MISMATCH;

        // All typed results fit on the stack. For other shapes, stage the
        // output separately so a backend failure never publishes partial data.
        uint64_t small[2]{};
        std::unique_ptr<uint64_t[]> large;
        uint64_t* staged = retc ? small : nullptr;
        if (retc > 2) {
            large.reset(new (std::nothrow) uint64_t[retc]{});
            if (!large) return SHVI_OUT_OF_MEMORY;
            staged = large.get();
        }
        const auto status = backend.dispatch(backend.user_data, hash, args, argc, staged, retc);
        if (status == SHVI_OK && retc) std::copy_n(staged, retc, results);
        return status;
    });
}
