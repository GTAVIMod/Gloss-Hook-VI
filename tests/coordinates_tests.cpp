#include "shvi/asi_loader.h"
#include "shvi/game_native.h"
#include "shvi/hud.h"
#include "shvi/runtime.h"
#include <natives.h>

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#define CHECK(condition)                                                            \
    do                                                                              \
    {                                                                               \
        if (!(condition))                                                           \
        {                                                                           \
            std::cerr << __FILE__ << ':' << __LINE__ << ": " << #condition << '\n'; \
            std::abort();                                                           \
        }                                                                           \
    } while (false)

namespace
{

constexpr uint64_t kBuildKey = UINT64_C(1794606036);
constexpr uint64_t kPlayerPedIdHash = UINT64_C(0x6471F11FF69D8A77);
constexpr uint64_t kDoesEntityExistHash = UINT64_C(0xD1F0E9882BD42914);
constexpr uint64_t kGetEntityCoordsHash = UINT64_C(0x6C660BB25792A0F9);
constexpr uint64_t kPedCell0 = UINT64_C(0x0123456789ABCDEF);
constexpr uint64_t kPedCell1 = UINT64_C(0xFEDCBA9876543210);

enum class failed_native
{
    none,
    player_ped_id,
    does_entity_exist,
    get_entity_coords
};

struct native_state
{
    bool offline = false;
    bool ped_exists = true;
    failed_native failure = failed_native::none;
    shvi::natives::Vector3 coords{-12.5f, 0.0f, 70.25f};
};

struct host_state
{
    std::vector<std::string> draws;
};

uint32_t float_bits(float value)
{
    uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

bool is_failure_for(failed_native failure, uint64_t hash)
{
    switch (failure)
    {
    case failed_native::player_ped_id:
        return hash == kPlayerPedIdHash;
    case failed_native::does_entity_exist:
        return hash == kDoesEntityExistHash;
    case failed_native::get_entity_coords:
        return hash == kGetEntityCoordsHash;
    case failed_native::none:
        return false;
    }
    CHECK(false);
    return false;
}

shvi_status SHVI_CALL dispatch_host(void *user_data, uint64_t operation_id,
                                    const uint64_t *arguments, uint32_t argument_count,
                                    uint64_t *out_result)
{
    auto &host = *static_cast<host_state *>(user_data);
    CHECK(operation_id == SHVI_OP_HUD_BOTTOM_RIGHT_TEXT);
    CHECK(arguments != nullptr && argument_count == 2);
    CHECK(arguments[0] != 0);
    CHECK(arguments[1] <= 256);

    const auto *text = reinterpret_cast<const char *>(static_cast<uintptr_t>(arguments[0]));
    const auto length = static_cast<std::size_t>(arguments[1]);
    host.draws.emplace_back(text, length);
    if (out_result != nullptr)
        *out_result = 0;
    return SHVI_OK;
}

shvi_status SHVI_CALL dispatch_game_native(void *user_data, uint64_t hash,
                                           const uint64_t *arguments, uint32_t argument_count,
                                           uint64_t *results, uint32_t result_count)
{
    auto &state = *static_cast<native_state *>(user_data);
    switch (hash)
    {
    case kPlayerPedIdHash:
        CHECK(arguments == nullptr && argument_count == 0);
        CHECK(results != nullptr && result_count == 2);
        break;
    case kDoesEntityExistHash:
        CHECK(arguments != nullptr && argument_count == 2);
        CHECK(arguments[0] == kPedCell0 && arguments[1] == kPedCell1);
        CHECK(results != nullptr && result_count == 1);
        break;
    case kGetEntityCoordsHash:
        CHECK(arguments != nullptr && argument_count == 3);
        CHECK(arguments[0] == kPedCell0 && arguments[1] == kPedCell1);
        CHECK(arguments[2] == 1);
        CHECK(results != nullptr && result_count == 2);
        break;
    default:
        CHECK(false);
        return SHVI_INVALID_ARGUMENT;
    }

    if (state.offline)
        return SHVI_NOT_FOUND;
    if (is_failure_for(state.failure, hash))
    {
        // Deliberately write poison cells: failed native results must not be consumed.
        for (uint32_t i = 0; i < result_count; ++i)
            results[i] = UINT64_C(0xDEADBEEFCAFEBABE);
        return SHVI_BUSY;
    }

    switch (hash)
    {
    case kPlayerPedIdHash:
        results[0] = kPedCell0;
        results[1] = kPedCell1;
        return SHVI_OK;
    case kDoesEntityExistHash:
        results[0] = state.ped_exists ? 1 : 0;
        return SHVI_OK;
    case kGetEntityCoordsHash:
    {
        const auto x = float_bits(state.coords.x);
        const auto y = float_bits(state.coords.y);
        const auto z = float_bits(state.coords.z);
        results[0] = uint64_t(x) | (uint64_t(y) << 32);
        results[1] = z;
        return SHVI_OK;
    }
    default:
        CHECK(false);
        return SHVI_INVALID_ARGUMENT;
    }
}

shvi_context *create_context(host_state &host, native_state &natives)
{
    const shvi_host_api host_api{sizeof(shvi_host_api), SHVI_ABI_VERSION,
                                 dispatch_host, &host};
    const shvi_game_native_api native_api{sizeof(shvi_game_native_api),
                                          SHVI_GAME_NATIVE_ABI_VERSION, kBuildKey,
                                          dispatch_game_native, &natives};
    shvi_context *context = nullptr;
    CHECK(shvi_context_create_with_natives(&host_api, &native_api, &context) == SHVI_OK);
    CHECK(context != nullptr);
    return context;
}

void expect_draw(shvi_context *context, host_state &host, native_state &natives,
                 shvi::natives::Vector3 coords, const char *expected)
{
    host.draws.clear();
    natives.failure = failed_native::none;
    natives.offline = false;
    natives.ped_exists = true;
    natives.coords = coords;
    CHECK(shvi_context_tick(context) == SHVI_OK);
    CHECK(host.draws.size() == 1);
    CHECK(host.draws[0] == expected);
}

void expect_no_draw(shvi_context *context, host_state &host)
{
    host.draws.clear();
    CHECK(shvi_context_tick(context) == SHVI_OK);
    CHECK(host.draws.empty());
}

void test_coordinates(const std::filesystem::path &asi_path)
{
    host_state host;
    native_state natives;
    shvi_context *const context = create_context(host, natives);

    const auto directory = asi_path.parent_path().wstring();
    CHECK(shvi_asi_open(context, directory.c_str()) == SHVI_OK);
    void *module = nullptr;
    void *plugin_state = nullptr;
    const auto absolute_path = asi_path.wstring();
    CHECK(shvi_asi_load(context, absolute_path.c_str(), &module, &plugin_state) == SHVI_OK);
    CHECK(module != nullptr);
    CHECK(plugin_state != nullptr);

    expect_draw(context, host, natives, {-12.5f, 0.0f, 70.25f},
                "X -12.50   Y 0.00   Z 70.25");
    expect_draw(context, host, natives, {7.25f, -9.5f, 0.0f},
                "X 7.25   Y -9.50   Z 0.00");
    expect_draw(context, host, natives, {0.0f, 0.0f, -0.5f},
                "X 0.00   Y 0.00   Z -0.50");

    host.draws.clear();
    natives.ped_exists = false;
    CHECK(shvi_context_tick(context) == SHVI_OK);
    CHECK(host.draws.empty());

    for (const auto failure : {failed_native::player_ped_id,
                               failed_native::does_entity_exist,
                               failed_native::get_entity_coords})
    {
        host.draws.clear();
        natives.ped_exists = true;
        natives.failure = failure;
        CHECK(shvi_context_tick(context) == SHVI_OK);
        CHECK(host.draws.empty());
    }

    const auto nan = std::numeric_limits<float>::quiet_NaN();
    const auto infinity = std::numeric_limits<float>::infinity();
    for (const auto coords : {shvi::natives::Vector3{nan, 1.0f, 2.0f},
                              shvi::natives::Vector3{1.0f, infinity, 2.0f},
                              shvi::natives::Vector3{1.0f, 2.0f, -infinity}})
    {
        host.draws.clear();
        natives.failure = failed_native::none;
        natives.ped_exists = true;
        natives.coords = coords;
        CHECK(shvi_context_tick(context) == SHVI_OK);
        CHECK(host.draws.empty());
    }

    // An offline host has no usable game-native backend and must not draw stale data.
    host.draws.clear();
    natives.offline = true;
    CHECK(shvi_context_tick(context) == SHVI_OK);
    CHECK(host.draws.empty());
    natives.offline = false;

    CHECK(shvi_asi_close(context) == SHVI_OK);
    expect_no_draw(context, host);
    CHECK(shvi_context_destroy(context) == SHVI_OK);
}

} // namespace

int main(int argc, char *argv[])
{
    CHECK(argc == 2);
    const auto asi_path = std::filesystem::u8path(argv[1]);
    CHECK(asi_path.is_absolute());
    CHECK(std::filesystem::is_regular_file(asi_path));
    test_coordinates(asi_path);
    std::cout << "shvi coordinates integration tests passed\n";
}
