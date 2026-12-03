#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <filesystem>
#include "shvi/asi_loader.h"
#include "shvi/game_native.h"
#include "shvi/plugin.hpp"

#include <cstdlib>
#include <iostream>
#include <vector>

#define CHECK(condition) do { \
    if (!(condition)) { \
        std::cerr << __FILE__ << ':' << __LINE__ << ": " << #condition << '\n'; \
        std::abort(); \
    } \
} while (false)

namespace {

constexpr uint64_t archive_size_operation = 1;
constexpr uint64_t archive_size = UINT64_C(0x100000042);
constexpr uint64_t echo_operation = UINT64_C(0xFEDCBA9876543210);
constexpr uint64_t reject_operation = 0;
constexpr uint64_t throw_operation = 2;
constexpr uint64_t reenter_operation = 3;
constexpr shvi_status host_rejected = 7;

void SHVI_CALL increment(shvi_context*, void* user_data) {
    ++*static_cast<unsigned*>(user_data);
}

struct host_state {
    shvi_context* context = nullptr;
    unsigned calls = 0;
    unsigned unexpected_ticks = 0;
};

shvi_status SHVI_CALL dispatch(void* user_data, uint64_t operation_id,
    const uint64_t* arguments, uint32_t argument_count, uint64_t* out_result) {
    auto& host = *static_cast<host_state*>(user_data);
    ++host.calls;
    CHECK(out_result != nullptr && *out_result == 0);
    switch (operation_id) {
    case archive_size_operation:
        CHECK(arguments == nullptr && argument_count == 0);
        *out_result = archive_size;
        return SHVI_OK;
    case echo_operation:
        CHECK(arguments != nullptr && argument_count == 2);
        *out_result = arguments[0] ^ arguments[1];
        return SHVI_OK;
    case reject_operation:
        *out_result = 10;
        return host_rejected;
    case throw_operation:
        *out_result = 20;
        throw 1;
    case reenter_operation: {
        CHECK(shvi_context_tick(host.context) == SHVI_BUSY);
        CHECK(shvi_context_destroy(host.context) == SHVI_BUSY);
        CHECK(shvi_invoke_native(host.context, archive_size_operation, nullptr, 0, nullptr)
            == SHVI_BUSY);
        shvi_tick_id id = 0;
        CHECK(shvi_register_tick(host.context, increment, &host.unexpected_ticks, &id)
            == SHVI_OK);
        CHECK(shvi_unregister_tick(host.context, id) == SHVI_OK);
        return SHVI_OK;
    }
    default:
        CHECK(false);
        return SHVI_INVALID_ARGUMENT;
    }
}

shvi_context* create_context(host_state& host) {
    const shvi_host_api api{sizeof(shvi_host_api), SHVI_ABI_VERSION, dispatch, &host};
    CHECK(shvi_context_create(&api, &host.context) == SHVI_OK);
    CHECK(host.context != nullptr);
    return host.context;
}

void test_host_api_and_invalid_arguments() {
    host_state host;
    struct extended_host_api {
        shvi_host_api base;
        uint64_t extension;
    } api{{sizeof(extended_host_api), SHVI_ABI_VERSION, dispatch, &host}, 0};
    CHECK(shvi_context_create(&api.base, &host.context) == SHVI_OK);
    shvi_context* const context = host.context;
    CHECK(context != nullptr);

    CHECK(shvi_context_create(&api.base, nullptr) == SHVI_INVALID_ARGUMENT);
    shvi_context* output = context;
    CHECK(shvi_context_create(nullptr, &output) == SHVI_INVALID_ARGUMENT);
    CHECK(output == nullptr);
    api.base.struct_size = sizeof(uint32_t);
    CHECK(shvi_context_create(&api.base, &output) == SHVI_ABI_MISMATCH);
    CHECK(output == nullptr);
    api.base.struct_size = sizeof(shvi_host_api);
    api.base.abi_version = SHVI_ABI_VERSION + 1;
    CHECK(shvi_context_create(&api.base, &output) == SHVI_ABI_MISMATCH);
    api.base.abi_version = SHVI_ABI_VERSION;
    api.base.dispatch_native = nullptr;
    api.base.user_data = nullptr;
    CHECK(shvi_context_create(&api.base, &output) == SHVI_INVALID_ARGUMENT);
    CHECK(output == nullptr);

    uint64_t result = 0;
    CHECK(shvi_invoke_native(context, archive_size_operation, nullptr, 0, &result) == SHVI_OK);
    CHECK(result == archive_size && host.calls == 1);
    CHECK(shvi_invoke_native(nullptr, archive_size_operation, nullptr, 0, &result)
        == SHVI_INVALID_ARGUMENT);
    CHECK(shvi_invoke_native(context, archive_size_operation, nullptr, 1, &result)
        == SHVI_INVALID_ARGUMENT);
    CHECK(result == archive_size && host.calls == 1);

    shvi_tick_id id = 42;
    CHECK(shvi_register_tick(context, nullptr, nullptr, &id) == SHVI_INVALID_ARGUMENT);
    CHECK(id == 0);
    id = 42;
    CHECK(shvi_register_tick(nullptr, increment, nullptr, &id) == SHVI_INVALID_ARGUMENT);
    CHECK(id == 0);
    CHECK(shvi_register_tick(context, increment, nullptr, nullptr) == SHVI_INVALID_ARGUMENT);
    CHECK(shvi_unregister_tick(nullptr, 1) == SHVI_INVALID_ARGUMENT);
    CHECK(shvi_unregister_tick(context, 0) == SHVI_INVALID_ARGUMENT);
    CHECK(shvi_unregister_tick(context, 42) == SHVI_NOT_FOUND);
    CHECK(shvi_context_tick(nullptr) == SHVI_INVALID_ARGUMENT);
    CHECK(shvi_context_tick(context) == SHVI_OK);
    CHECK(shvi_context_destroy(nullptr) == SHVI_INVALID_ARGUMENT);
    CHECK(shvi_context_destroy(context) == SHVI_OK);
}

void test_native_dispatch() {
    host_state host;
    shvi_context* const context = create_context(host);
    uint64_t args[] = {UINT64_C(0x100000000), UINT64_C(0x10)};
    CHECK(shvi_invoke_native(context, echo_operation, args, 2, args) == SHVI_OK);
    CHECK(args[0] == UINT64_C(0x100000010));
    CHECK(shvi_invoke_native(context, reject_operation, nullptr, 0, args) == host_rejected);
    CHECK(shvi_invoke_native(context, throw_operation, nullptr, 0, args) == SHVI_CALLBACK_EXCEPTION);
    CHECK(args[0] == UINT64_C(0x100000010));
    CHECK(shvi_invoke_native(context, reenter_operation, nullptr, 0, args) == SHVI_OK);
    CHECK(args[0] == 0);
    CHECK(shvi_invoke_native(context, archive_size_operation, nullptr, 0, nullptr) == SHVI_OK);
    CHECK(host.calls == 5);
    CHECK(shvi_context_tick(context) == SHVI_OK);
    CHECK(host.unexpected_ticks == 0);
    CHECK(shvi_context_destroy(context) == SHVI_OK);
}

struct tick_state {
    std::vector<int> order;
    shvi_tick_id first = 0;
    shvi_tick_id skipped = 0;
    shvi_tick_id later = 0;
    bool first_exception = true;
};

void SHVI_CALL later_tick(shvi_context*, void* user_data) {
    static_cast<tick_state*>(user_data)->order.push_back(5);
}

void SHVI_CALL mutate_tick(shvi_context* context, void* user_data) {
    auto& state = *static_cast<tick_state*>(user_data);
    state.order.push_back(1);
    CHECK(shvi_unregister_tick(context, state.first) == SHVI_OK);
    CHECK(shvi_unregister_tick(context, state.first) == SHVI_NOT_FOUND);
    CHECK(shvi_unregister_tick(context, state.skipped) == SHVI_OK);
    CHECK(shvi_register_tick(context, later_tick, &state, &state.later) == SHVI_OK);
    CHECK(state.later > state.skipped);
    CHECK(shvi_context_tick(context) == SHVI_BUSY);
    CHECK(shvi_context_destroy(context) == SHVI_BUSY);
    uint64_t result = 0;
    CHECK(shvi_invoke_native(context, archive_size_operation, nullptr, 0, &result) == SHVI_OK);
    CHECK(result == archive_size);
}

void SHVI_CALL may_throw_tick(shvi_context*, void* user_data) {
    auto& state = *static_cast<tick_state*>(user_data);
    state.order.push_back(3);
    if (state.first_exception) {
        state.first_exception = false;
        throw 2;
    }
}

void SHVI_CALL regular_tick(shvi_context*, void* user_data) {
    static_cast<tick_state*>(user_data)->order.push_back(4);
}

void test_tick_order_and_reentrancy() {
    host_state host;
    shvi_context* const context = create_context(host);
    tick_state state;
    unsigned skipped_calls = 0;
    shvi_tick_id may_throw_id = 0;
    shvi_tick_id regular_id = 0;
    CHECK(shvi_register_tick(context, mutate_tick, &state, &state.first) == SHVI_OK);
    CHECK(shvi_register_tick(context, increment, &skipped_calls, &state.skipped) == SHVI_OK);
    CHECK(shvi_register_tick(context, may_throw_tick, &state, &may_throw_id) == SHVI_OK);
    CHECK(shvi_register_tick(context, regular_tick, &state, &regular_id) == SHVI_OK);
    CHECK(shvi_context_tick(context) == SHVI_CALLBACK_EXCEPTION);
    CHECK((state.order == std::vector<int>{1, 3, 4}));
    CHECK(shvi_unregister_tick(context, state.skipped) == SHVI_NOT_FOUND);
    CHECK(shvi_context_tick(context) == SHVI_OK);
    CHECK((state.order == std::vector<int>{1, 3, 4, 3, 4, 5}));
    CHECK(skipped_calls == 0 && host.calls == 1);
    CHECK(shvi_context_destroy(context) == SHVI_OK);
    CHECK(state.order.size() == 6);
}

// Exercise raw cell buffers wider than the typed SDK, including a failed write.
void test_raw_game_native_api() {
    host_state host;
    const shvi_host_api base{sizeof(shvi_host_api), SHVI_ABI_VERSION, dispatch, &host};
    const auto backend = [](void* user, uint64_t hash, const uint64_t*, uint32_t,
                            uint64_t* result, uint32_t count) -> shvi_status {
        auto* context = static_cast<host_state*>(user)->context;
        CHECK(shvi_context_destroy(context) == SHVI_BUSY);
        CHECK(shvi_invoke_native(context, archive_size_operation, nullptr, 0, nullptr) == SHVI_BUSY);
        CHECK(shvi_invoke_game_native(context, 17, 99, nullptr, 0, nullptr, 0) == SHVI_BUSY);
        CHECK(count == 3);
        for (uint32_t i = 0; i < count; ++i) {
            CHECK(result[i] == 0);
            result[i] = 10 + i;
        }
        if (hash == 99) throw 1;
        return SHVI_OK;
    };
    shvi_game_native_api api{sizeof(shvi_game_native_api), SHVI_GAME_NATIVE_ABI_VERSION,
                             17, backend, &host};
    CHECK(shvi_context_create_with_natives(&base, nullptr, &host.context) == SHVI_INVALID_ARGUMENT);
    CHECK(shvi_context_create_with_natives(&base, &api, nullptr) == SHVI_INVALID_ARGUMENT);
    api.struct_size = sizeof(uint32_t);
    CHECK(shvi_context_create_with_natives(&base, &api, &host.context) == SHVI_ABI_MISMATCH);
    api.struct_size = sizeof(api);
    ++api.abi_version;
    CHECK(shvi_context_create_with_natives(&base, &api, &host.context) == SHVI_ABI_MISMATCH);
    api.abi_version = SHVI_GAME_NATIVE_ABI_VERSION;
    CHECK(shvi_context_create_with_natives(&base, &api, &host.context) == SHVI_OK);
    uint64_t out[]{1, 2, 3};
    CHECK(shvi_invoke_game_native(host.context, 17, 99, nullptr, 1, out, 3) == SHVI_INVALID_ARGUMENT);
    CHECK(shvi_invoke_game_native(host.context, 17, 99, nullptr, 0, nullptr, 3) == SHVI_INVALID_ARGUMENT);
    CHECK(shvi_invoke_game_native(host.context, 17, 99, nullptr, 0, out, 3) == SHVI_CALLBACK_EXCEPTION);
    CHECK(out[0] == 1 && out[1] == 2 && out[2] == 3);
    CHECK(shvi_invoke_game_native(host.context, 17, 100, nullptr, 0, out, 3) == SHVI_OK);
    CHECK(out[0] == 10 && out[1] == 11 && out[2] == 12);
    CHECK(shvi_context_destroy(host.context) == SHVI_OK);
}

void test_cpp_tick_subscription() {
    struct Script {
        void on_tick(const shvi::Tick& tick) {
            CHECK(tick.script_archive_size() == archive_size);
        }
    };
    host_state host;
    auto* context = create_context(host);
    {
        shvi::TickPlugin<Script> plugin{*context};
        CHECK(plugin.start() == SHVI_OK);
        CHECK(plugin.start() == SHVI_BUSY);
        CHECK(shvi_context_tick(context) == SHVI_OK && host.calls == 1);
    }
    CHECK(shvi_context_tick(context) == SHVI_OK && host.calls == 1);
    CHECK(shvi_context_destroy(context) == SHVI_OK);
}

void test_independent_contexts() {
    host_state first_host;
    host_state second_host;
    shvi_context* const first_context = create_context(first_host);
    shvi_context* const second_context = create_context(second_host);
    unsigned first_count = 0;
    unsigned second_count = 0;
    shvi_tick_id first_id = 0;
    shvi_tick_id second_id = 0;
    CHECK(shvi_register_tick(first_context, increment, &first_count, &first_id) == SHVI_OK);
    CHECK(shvi_register_tick(second_context, increment, &second_count, &second_id) == SHVI_OK);
    CHECK(shvi_context_tick(first_context) == SHVI_OK);
    CHECK(first_count == 1 && second_count == 0);
    CHECK(shvi_unregister_tick(first_context, first_id) == SHVI_OK);
    CHECK(shvi_context_destroy(first_context) == SHVI_OK);
    CHECK(shvi_context_tick(second_context) == SHVI_OK);
    CHECK(second_count == 1);
    CHECK(shvi_unregister_tick(second_context, second_id) == SHVI_OK);
    CHECK(shvi_context_destroy(second_context) == SHVI_OK);
}

void test_asi_failures(const wchar_t* fixture) {
    const std::filesystem::path file(fixture);
    host_state host;
    auto* ctx = create_context(host);
    CHECK(shvi_asi_open(ctx, file.parent_path().c_str()) == SHVI_OK);
    auto mode = [](const wchar_t* value) { CHECK(SetEnvironmentVariableW(L"SHVI_TEST_PLUGIN_MODE", value)); };
    // The plugin never starts when its ABI does not match.
    mode(L"V");
    CHECK(shvi_asi_load(ctx, fixture, nullptr, nullptr) == SHVI_ABI_MISMATCH);
    CHECK(!GetModuleHandleW(fixture));
    // A failed start registered tick #1. It must be gone before the module unloads.
    mode(L"F");
    CHECK(shvi_asi_load(ctx, fixture, nullptr, nullptr) == SHVI_PLUGIN_LOAD_FAILED);
    CHECK(shvi_unregister_tick(ctx, 1) == SHVI_NOT_FOUND);
    CHECK(!GetModuleHandleW(fixture));
    mode(L"R");
    CHECK(shvi_asi_load(ctx, fixture, nullptr, nullptr) == SHVI_OK);
    CHECK(shvi_context_tick(ctx) == SHVI_OK); // Parent #2 registers child #3.
    CHECK(shvi_context_destroy(ctx) == SHVI_BUSY);
    CHECK(GetModuleHandleW(fixture));
    mode(L"S");
    CHECK(shvi_asi_close(ctx) == SHVI_OK);
    CHECK(!GetModuleHandleW(fixture));
    CHECK(shvi_unregister_tick(ctx, 2) == SHVI_NOT_FOUND);
    CHECK(shvi_unregister_tick(ctx, 3) == SHVI_NOT_FOUND);
    CHECK(shvi_context_tick(ctx) == SHVI_OK);
    CHECK(shvi_context_destroy(ctx) == SHVI_OK);
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    if (argc == 2) {
        test_asi_failures(argv[1]);
        return 0;
    }
    test_host_api_and_invalid_arguments();
    test_native_dispatch();
    test_tick_order_and_reentrancy();
    test_cpp_tick_subscription();
    test_independent_contexts();
    test_raw_game_native_api();
    std::cout << "shvi runtime tests passed\n";
    return 0;
}
