#include <natives.h>

#include "shvi/game_native.h"

#include <cstdlib>
#include <cstring>
#include <iostream>
#include <type_traits>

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

    using shvi::natives::Blip;
    using shvi::natives::Cam;
    using shvi::natives::Interior;
    using shvi::natives::ItemSet;
    using shvi::natives::ScrHandle;

    template <typename T, typename... OtherHandles>
    constexpr bool is_distinct_single_slot_handle =
        std::is_same_v<std::underlying_type_t<T>, int32_t> && shvi::native_detail::width<T>() == 1 &&
        !std::is_convertible_v<T, int32_t> && !std::is_convertible_v<int32_t, T> &&
        ((!std::is_convertible_v<T, OtherHandles> && !std::is_convertible_v<OtherHandles, T>) && ...);

    static_assert(is_distinct_single_slot_handle<Cam, Blip, Interior, ScrHandle, ItemSet>);
    static_assert(is_distinct_single_slot_handle<Blip, Interior, ScrHandle, ItemSet>);
    static_assert(is_distinct_single_slot_handle<Interior, ScrHandle, ItemSet>);
    static_assert(is_distinct_single_slot_handle<ScrHandle, ItemSet>);
    static_assert(is_distinct_single_slot_handle<ItemSet>);

    static_assert(std::is_same_v<decltype(&shvi::natives::CAM::CREATE_CAMERA),
                                 shvi_status (*)(shvi_context *, uint32_t, bool, Cam &) noexcept>);
    static_assert(std::is_same_v<decltype(&shvi::natives::CAM::DOES_CAM_EXIST),
                                 shvi_status (*)(shvi_context *, Cam, bool &) noexcept>);
    static_assert(std::is_same_v<decltype(&shvi::natives::HUD::DOES_BLIP_EXIST),
                                 shvi_status (*)(shvi_context *, Blip, bool &) noexcept>);
    static_assert(std::is_same_v<decltype(&shvi::natives::INTERIOR::GET_INTERIOR_FROM_PRIMARY_VIEW),
                                 shvi_status (*)(shvi_context *, Interior &) noexcept>);

    // These are the build key and full native hashes emitted in include/natives.h.
    constexpr uint64_t kViBuildKey = UINT64_C(1794606036);
    constexpr uint64_t kGetGameTimerHash = UINT64_C(0x582C0998B0981713);
    constexpr uint64_t kGetFrameTimeHash = UINT64_C(0xEB31C3C7A18DFDD6);
    constexpr uint64_t kSetClockTimeHash = UINT64_C(0x04D21127C5AD3A60);
    constexpr uint64_t kPlayerPedIdHash = UINT64_C(0x6471F11FF69D8A77);
    constexpr uint64_t kGetEntityCoordsHash = UINT64_C(0x6C660BB25792A0F9);
    constexpr uint64_t kCreateCameraHash = UINT64_C(0x15B993B9A8320786);
    constexpr uint64_t kDoesCamExistHash = UINT64_C(0x89B028FBEAC52BA8);
    constexpr uint64_t kDoesBlipExistHash = UINT64_C(0xBF7F4C4E327D05E8);
    constexpr uint64_t kGetInteriorFromPrimaryViewHash = UINT64_C(0x0EDA39AA4375D7E0);
    constexpr uint64_t kSingleSlotProbeHash = UINT64_C(0xABCD1234EF567890);
    constexpr uint64_t kRawHash = UINT64_C(0xFEDCBA9876543210);
    constexpr uint64_t kRawResult = UINT64_C(0xA1B2C3D4E5F60718);
    constexpr uint64_t kPedCell0 = UINT64_C(0x0123456789ABCDEF);
    constexpr uint64_t kPedCell1 = UINT64_C(0xFEDCBA9876543210);
    constexpr int32_t kTimerResult = -123456789;
    constexpr uint32_t kCameraModelHash = UINT32_C(0xF1234567);
    constexpr int32_t kCameraHandle = -12345;
    constexpr int32_t kBlipHandle = -27;
    constexpr int32_t kSingleSlotProbeInput = -7;
    constexpr uint32_t kSingleSlotProbeMarker = UINT32_C(0xDABC1234);
    constexpr shvi_status kBackendError = SHVI_BUSY;

    enum class native_case
    {
        none,
        timer,
        frame_time,
        set_clock_time,
        player_ped_id,
        entity_coords,
        create_camera,
        does_cam_exist,
        does_blip_exist,
        get_interior_from_primary_view,
        single_slot_probe,
        raw_c_abi
    };

    struct host_state
    {
        uint32_t calls = 0;
    };

    struct native_state
    {
        native_case expected = native_case::none;
        bool fail = false;
        uint32_t calls = 0;
    };

    uint32_t float_bits(float value)
    {
        uint32_t bits = 0;
        std::memcpy(&bits, &value, sizeof(bits));
        return bits;
    }

    float float_from_bits(uint32_t bits)
    {
        float value = 0.0f;
        std::memcpy(&value, &bits, sizeof(value));
        return value;
    }

    uint64_t expected_hash(native_case call)
    {
        switch (call)
        {
        case native_case::timer:
            return kGetGameTimerHash;
        case native_case::frame_time:
            return kGetFrameTimeHash;
        case native_case::set_clock_time:
            return kSetClockTimeHash;
        case native_case::player_ped_id:
            return kPlayerPedIdHash;
        case native_case::entity_coords:
            return kGetEntityCoordsHash;
        case native_case::create_camera:
            return kCreateCameraHash;
        case native_case::does_cam_exist:
            return kDoesCamExistHash;
        case native_case::does_blip_exist:
            return kDoesBlipExistHash;
        case native_case::get_interior_from_primary_view:
            return kGetInteriorFromPrimaryViewHash;
        case native_case::single_slot_probe:
            return kSingleSlotProbeHash;
        case native_case::raw_c_abi:
            return kRawHash;
        case native_case::none:
            break;
        }
        CHECK(false);
        return 0;
    }

    shvi_status SHVI_CALL dispatch_host(void *user_data, uint64_t,
                                        const uint64_t *, uint32_t, uint64_t *out_result)
    {
        auto &host = *static_cast<host_state *>(user_data);
        ++host.calls;
        if (out_result)
            *out_result = UINT64_C(0xBAD0);
        return SHVI_OK;
    }

    shvi_status SHVI_CALL dispatch_game_native(void *user_data, uint64_t hash,
                                               const uint64_t *args, uint32_t argc, uint64_t *results, uint32_t retc)
    {
        auto &state = *static_cast<native_state *>(user_data);
        ++state.calls;
        CHECK(state.expected != native_case::none);
        CHECK(hash == expected_hash(state.expected));

        switch (state.expected)
        {
        case native_case::timer:
        case native_case::frame_time:
        case native_case::player_ped_id:
        case native_case::get_interior_from_primary_view:
            CHECK(args == nullptr && argc == 0);
            break;
        case native_case::set_clock_time:
            CHECK(args != nullptr && argc == 4);
            CHECK(args[0] == 23 && args[1] == 58 && args[2] == 59 && args[3] == 0);
            break;
        case native_case::entity_coords:
            CHECK(args != nullptr && argc == 3);
            CHECK(args[0] == kPedCell0 && args[1] == kPedCell1 && args[2] == 1);
            break;
        case native_case::create_camera:
            CHECK(args != nullptr && argc == 2);
            CHECK(args[0] == kCameraModelHash && args[1] == 1);
            break;
        case native_case::does_cam_exist:
            CHECK(args != nullptr && argc == 1);
            CHECK(args[0] == static_cast<uint32_t>(kCameraHandle));
            break;
        case native_case::does_blip_exist:
            CHECK(args != nullptr && argc == 1);
            CHECK(args[0] == static_cast<uint32_t>(kBlipHandle));
            break;
        case native_case::single_slot_probe:
            CHECK(args != nullptr && argc == 2);
            CHECK(args[0] == static_cast<uint32_t>(kSingleSlotProbeInput));
            CHECK(args[1] == kSingleSlotProbeMarker);
            break;
        case native_case::raw_c_abi:
            CHECK(args != nullptr && argc == 2);
            CHECK(args[0] == UINT64_C(0x80000000ABCDEF01));
            CHECK(args[1] == UINT64_C(0xFEDCBA9876543210));
            break;
        case native_case::none:
            CHECK(false);
            break;
        }

        const uint32_t expected_retc =
            state.expected == native_case::set_clock_time ? 0u : state.expected == native_case::player_ped_id || state.expected == native_case::entity_coords ? 2u
                                                                                                                                                              : 1u;
        CHECK(retc == expected_retc);
        CHECK((results == nullptr) == (retc == 0));

        if (state.fail)
        {
            for (uint32_t i = 0; i < retc; ++i)
            {
                results[i] = UINT64_C(0xDEADBEEFCAFEBABE);
            }
            return kBackendError;
        }

        switch (state.expected)
        {
        case native_case::timer:
            results[0] = static_cast<uint32_t>(kTimerResult);
            break;
        case native_case::frame_time:
            results[0] = float_bits(1.25f);
            break;
        case native_case::set_clock_time:
            break;
        case native_case::player_ped_id:
            results[0] = kPedCell0;
            results[1] = kPedCell1;
            break;
        case native_case::entity_coords:
        {
            const uint32_t x = float_bits(12.5f);
            const uint32_t y = float_bits(-3.25f);
            const uint32_t z = float_bits(0.125f);
            results[0] = uint64_t(x) | (uint64_t(y) << 32);
            results[1] = z;
            break;
        }
        case native_case::create_camera:
            results[0] = UINT64_C(0x5BADCAFE00000000) | static_cast<uint32_t>(kCameraHandle);
            break;
        case native_case::does_cam_exist:
            results[0] = UINT64_C(0x1234567800000002);
            break;
        case native_case::does_blip_exist:
            results[0] = UINT64_C(0x1234567800000000);
            break;
        case native_case::get_interior_from_primary_view:
        case native_case::single_slot_probe:
            results[0] = UINT64_C(0xBADC0FFE80000000);
            break;
        case native_case::raw_c_abi:
            results[0] = kRawResult;
            break;
        case native_case::none:
            CHECK(false);
            break;
        }
        return SHVI_OK;
    }

    shvi_host_api make_host_api(host_state &host)
    {
        return {sizeof(shvi_host_api), SHVI_ABI_VERSION, dispatch_host, &host};
    }

    shvi_context *create_context(host_state &host, native_state &natives,
                                 uint64_t backend_build_key)
    {
        const shvi_host_api host_api = make_host_api(host);
        const shvi_game_native_api native_api{
            sizeof(shvi_game_native_api), SHVI_GAME_NATIVE_ABI_VERSION,
            backend_build_key, dispatch_game_native, &natives};
        shvi_context *context = nullptr;
        CHECK(shvi_context_create_with_natives(&host_api, &native_api, &context) == SHVI_OK);
        CHECK(context != nullptr);
        return context;
    }

    void test_typed_native_wrappers_and_c_abi()
    {
        host_state host;
        native_state natives;
        shvi_context *const context = create_context(host, natives, kViBuildKey);

        natives.expected = native_case::timer;
        int32_t timer = 0;
        CHECK(shvi::natives::MISC::GET_GAME_TIMER(context, timer) == SHVI_OK);
        CHECK(timer == kTimerResult);

        natives.expected = native_case::frame_time;
        float frame_time = 0.0f;
        CHECK(shvi::natives::MISC::GET_FRAME_TIME(context, frame_time) == SHVI_OK);
        CHECK(float_bits(frame_time) == float_bits(1.25f));

        natives.expected = native_case::set_clock_time;
        CHECK(shvi::natives::CLOCK::SET_CLOCK_TIME(context, 23, 58, 59, false) == SHVI_OK);

        natives.expected = native_case::player_ped_id;
        shvi::natives::Ped ped{};
        CHECK(shvi::natives::PLAYER::PLAYER_PED_ID(context, ped) == SHVI_OK);
        CHECK(ped.cells[0] == kPedCell0 && ped.cells[1] == kPedCell1);

        natives.expected = native_case::entity_coords;
        shvi::natives::Vector3 coords{99.0f, 98.0f, 97.0f};
        // Passing Ped here also checks its implicit conversion to the two-cell Entity base.
        CHECK(shvi::natives::ENTITY::GET_ENTITY_COORDS(context, ped, true, coords) == SHVI_OK);
        CHECK(coords.x == 12.5f && coords.y == -3.25f && coords.z == 0.125f);

        // Exercise the C ABI with a value whose upper 32 hash bits are nonzero.
        natives.expected = native_case::raw_c_abi;
        const uint64_t raw_args[] = {
            UINT64_C(0x80000000ABCDEF01), UINT64_C(0xFEDCBA9876543210)};
        uint64_t raw_result = 0;
        CHECK(shvi_invoke_game_native(context, kViBuildKey, kRawHash,
                                      raw_args, 2, &raw_result, 1) == SHVI_OK);
        CHECK(raw_result == kRawResult);

        // A mismatched direct C ABI build key is rejected before the backend runs.
        const uint32_t calls_before_mismatch = natives.calls;
        raw_result = UINT64_C(0xABCDEF);
        CHECK(shvi_invoke_game_native(context, kViBuildKey + 1, kRawHash,
                                      raw_args, 2, &raw_result, 1) == SHVI_ABI_MISMATCH);
        CHECK(raw_result == UINT64_C(0xABCDEF));
        CHECK(natives.calls == calls_before_mismatch);

        CHECK(host.calls == 0);
        CHECK(shvi_context_destroy(context) == SHVI_OK);
    }

    template <typename Handle>
    void check_single_slot_handle_dispatch(shvi_context *context)
    {
        auto handle = static_cast<Handle>(kSingleSlotProbeInput);
        CHECK(shvi::native_detail::call_result(context, kViBuildKey, kSingleSlotProbeHash,
                                               handle, handle, kSingleSlotProbeMarker) == SHVI_OK);
        CHECK(static_cast<int32_t>(handle) == INT32_MIN);
    }

    void test_single_slot_handle_dispatch()
    {
        host_state host;
        native_state natives;
        shvi_context *const context = create_context(host, natives, kViBuildKey);
        natives.expected = native_case::single_slot_probe;

        check_single_slot_handle_dispatch<Cam>(context);
        check_single_slot_handle_dispatch<Blip>(context);
        check_single_slot_handle_dispatch<Interior>(context);
        check_single_slot_handle_dispatch<ScrHandle>(context);
        check_single_slot_handle_dispatch<ItemSet>(context);

        CHECK(natives.calls == 5);
        CHECK(host.calls == 0);
        CHECK(shvi_context_destroy(context) == SHVI_OK);
    }

    void test_single_slot_handle_wrappers()
    {
        host_state host;
        native_state natives;
        shvi_context *const context = create_context(host, natives, kViBuildKey);

        natives.expected = native_case::create_camera;
        Cam camera{};
        CHECK(shvi::natives::CAM::CREATE_CAMERA(context, kCameraModelHash, true, camera) == SHVI_OK);
        CHECK(static_cast<int32_t>(camera) == kCameraHandle);

        natives.expected = native_case::does_cam_exist;
        bool cam_exists = false;
        CHECK(shvi::natives::CAM::DOES_CAM_EXIST(context, camera, cam_exists) == SHVI_OK);
        CHECK(cam_exists);

        natives.expected = native_case::does_blip_exist;
        const auto blip = static_cast<Blip>(kBlipHandle);
        bool blip_exists = true;
        CHECK(shvi::natives::HUD::DOES_BLIP_EXIST(context, blip, blip_exists) == SHVI_OK);
        CHECK(!blip_exists);

        natives.expected = native_case::get_interior_from_primary_view;
        Interior interior{};
        CHECK(shvi::natives::INTERIOR::GET_INTERIOR_FROM_PRIMARY_VIEW(context, interior) == SHVI_OK);
        CHECK(static_cast<int32_t>(interior) == INT32_MIN);

        natives.fail = true;

        natives.expected = native_case::create_camera;
        const auto original_camera = camera;
        CHECK(shvi::natives::CAM::CREATE_CAMERA(context, kCameraModelHash, true, camera) == kBackendError);
        CHECK(camera == original_camera);

        natives.expected = native_case::does_cam_exist;
        cam_exists = false;
        CHECK(shvi::natives::CAM::DOES_CAM_EXIST(context, camera, cam_exists) == kBackendError);
        CHECK(!cam_exists);

        natives.expected = native_case::does_blip_exist;
        CHECK(shvi::natives::HUD::DOES_BLIP_EXIST(context, blip, blip_exists) == kBackendError);
        CHECK(!blip_exists);

        natives.expected = native_case::get_interior_from_primary_view;
        const auto original_interior = interior;
        CHECK(shvi::natives::INTERIOR::GET_INTERIOR_FROM_PRIMARY_VIEW(context, interior) == kBackendError);
        CHECK(interior == original_interior);

        CHECK(natives.calls == 8);
        CHECK(host.calls == 0);
        CHECK(shvi_context_destroy(context) == SHVI_OK);
    }

    void test_native_wrappers_without_game_backend()
    {
        host_state host;
        const shvi_host_api host_api = make_host_api(host);
        shvi_context *context = nullptr;
        CHECK(shvi_context_create(&host_api, &context) == SHVI_OK);
        CHECK(context != nullptr);

        int32_t timer = 7654321;
        CHECK(shvi::natives::MISC::GET_GAME_TIMER(context, timer) == SHVI_NOT_FOUND);
        CHECK(timer == 7654321);
        // Native calls must not fall back to the offline/package host dispatcher.
        CHECK(host.calls == 0);
        CHECK(shvi_context_destroy(context) == SHVI_OK);
    }

    void test_wrapper_build_mismatch_and_error_outputs()
    {
        host_state mismatch_host;
        native_state mismatch_natives;
        shvi_context *const mismatch_context =
            create_context(mismatch_host, mismatch_natives, kViBuildKey + 1);
        int32_t mismatch_timer = 123456;
        CHECK(shvi::natives::MISC::GET_GAME_TIMER(mismatch_context, mismatch_timer) == SHVI_ABI_MISMATCH);
        CHECK(mismatch_timer == 123456);
        CHECK(mismatch_natives.calls == 0 && mismatch_host.calls == 0);
        CHECK(shvi_context_destroy(mismatch_context) == SHVI_OK);

        host_state host;
        native_state natives;
        shvi_context *const context = create_context(host, natives, kViBuildKey);
        natives.fail = true;

        natives.expected = native_case::timer;
        int32_t timer = -7654321;
        CHECK(shvi::natives::MISC::GET_GAME_TIMER(context, timer) == kBackendError);
        CHECK(timer == -7654321);

        natives.expected = native_case::frame_time;
        float frame_time = -13.25f;
        const uint32_t frame_time_before = float_bits(frame_time);
        CHECK(shvi::natives::MISC::GET_FRAME_TIME(context, frame_time) == kBackendError);
        CHECK(float_bits(frame_time) == frame_time_before);

        natives.expected = native_case::set_clock_time;
        CHECK(shvi::natives::CLOCK::SET_CLOCK_TIME(context, 23, 58, 59, false) == kBackendError);

        natives.expected = native_case::player_ped_id;
        shvi::natives::Ped ped{};
        ped.cells = {UINT64_C(0x1111222233334444), UINT64_C(0x5555666677778888)};
        const auto ped_before = ped.cells;
        CHECK(shvi::natives::PLAYER::PLAYER_PED_ID(context, ped) == kBackendError);
        CHECK(ped.cells == ped_before);

        natives.expected = native_case::entity_coords;
        shvi::natives::Ped input_ped{};
        input_ped.cells = {kPedCell0, kPedCell1};
        shvi::natives::Vector3 coords{-10.0f, 20.0f, -30.0f};
        const uint32_t x_before = float_bits(coords.x);
        const uint32_t y_before = float_bits(coords.y);
        const uint32_t z_before = float_bits(coords.z);
        CHECK(shvi::natives::ENTITY::GET_ENTITY_COORDS(context, input_ped, true, coords) == kBackendError);
        CHECK(float_bits(coords.x) == x_before);
        CHECK(float_bits(coords.y) == y_before);
        CHECK(float_bits(coords.z) == z_before);

        CHECK(natives.calls == 5);
        CHECK(host.calls == 0);
        CHECK(shvi_context_destroy(context) == SHVI_OK);
    }

} // namespace

int main()
{
    test_typed_native_wrappers_and_c_abi();
    test_single_slot_handle_dispatch();
    test_single_slot_handle_wrappers();
    test_native_wrappers_without_game_backend();
    test_wrapper_build_mismatch_and_error_outputs();
    std::cout << "shvi native SDK tests passed\n";
}
