#pragma once

#include "shvi/package_ops.h"
#include "shvi/runtime.h"

#include <cstdint>
#include <memory>
#include <optional>

namespace shvi {

// Borrowed for a single on_tick call, on the context's owner thread.
class Tick {
public:
    Tick(const Tick&) = delete;
    Tick& operator=(const Tick&) = delete;

    shvi_context& context() const noexcept { return context_; }
    bool active() const noexcept { return registration_ == tick_id_; }

    std::optional<std::uint64_t> script_archive_size() const noexcept {
        return query(SHVI_OP_SCRIPT_ARCHIVE_SIZE);
    }

    std::optional<std::uint64_t> present_token() const noexcept {
        return query(SHVI_OP_PRESENT_TOKEN);
    }

private:
    template <class Script> friend class TickPlugin;

    Tick(shvi_context& context, const shvi_tick_id& registration) noexcept
        : context_(context), registration_(registration), tick_id_(registration) {}

    std::optional<std::uint64_t> query(std::uint64_t operation) const noexcept {
        // A previous dispatch may have stopped or replaced this registration.
        if (!active()) return std::nullopt;
        std::uint64_t value{};
        if (shvi_invoke_native(&context_, operation, nullptr, 0, &value) != SHVI_OK)
            return std::nullopt;
        return value;
    }

    shvi_context& context_;
    const shvi_tick_id& registration_;
    const shvi_tick_id tick_id_;
};

// The host context must outlive this subscription, including any active callback.
// Script is default-constructed and supplies void on_tick(const shvi::Tick&).
template <class Script>
class TickPlugin {
public:
    explicit TickPlugin(shvi_context& context) : context_(context) {}
    TickPlugin(const TickPlugin&) = delete;
    TickPlugin& operator=(const TickPlugin&) = delete;
    ~TickPlugin() { stop(); }

    shvi_status start() noexcept {
        if (state_->registration) return SHVI_BUSY;
        return shvi_register_tick(&context_, on_tick, this, &state_->registration);
    }

    shvi_status stop() noexcept {
        if (!state_->registration) return SHVI_OK;
        const auto status = shvi_unregister_tick(&context_, state_->registration);
        if (status != SHVI_OK && status != SHVI_NOT_FOUND) return status;
        state_->registration = 0;
        return SHVI_OK;
    }

    const Script& script() const noexcept { return state_->script; }

private:
    struct State {
        Script script{};
        shvi_tick_id registration{};
    };

    static void SHVI_CALL on_tick(shvi_context* context, void* handle) {
        // Keep the script alive if the host destroys the plugin during dispatch.
        const auto state = static_cast<TickPlugin*>(handle)->state_;
        const Tick tick{*context, state->registration};
        state->script.on_tick(tick);
    }

    shvi_context& context_;
    std::shared_ptr<State> state_ = std::make_shared<State>();
};

} // namespace shvi
