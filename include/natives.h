// License for derived data: Creative Commons Attribution 4.0 International (CC BY 4.0)
// https://creativecommons.org/licenses/by/4.0/
// Changes: selected reviewed signatures and mapped native types to the SDK's C++17 types.
// Each selected native retains its source confidence label.

// clang-format off
#ifndef SHVI_NATIVES_H
#define SHVI_NATIVES_H

#include "shvi/native_call.hpp"

#include <stdint.h>

namespace shvi::natives::AITRANSPORT {

// Source confidence: corroborated
inline shvi_status GET_TRANSPORT_CONFIG_FLAG(
    shvi_context* context, shvi::natives::Entity arg_transportEntity, int32_t arg_flagId,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x33E332430C7D36D3), out, arg_transportEntity,
        arg_flagId);
}

// Source confidence: corroborated
inline shvi_status IS_PED_EXITING_TRANSPORT(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity arg_transportEntity,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x9FEA8FB799F9C643), out, arg_ped,
        arg_transportEntity);
}

// Source confidence: corroborated
inline shvi_status SET_PED_OFF_TRANSPORT_SEAT(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_flags) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xBCFAC802777927C5), arg_ped, arg_flags);
}

// Source confidence: corroborated
inline shvi_status SET_TRANSPORT_CONFIG_FLAG(
    shvi_context* context, shvi::natives::Entity arg_transportEntity, int32_t arg_flagId,
    bool arg_value) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD9CCAFF54577E7DE), arg_transportEntity,
        arg_flagId, arg_value);
}

// Source confidence: corroborated
inline shvi_status IS_PED_ENTERING_TRANSPORT(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity arg_transportEntity,
    bool arg_p2, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF403FF699E619C67), out, arg_ped,
        arg_transportEntity, arg_p2);
}

}  // namespace shvi::natives::AITRANSPORT

namespace shvi::natives::ATTRIBUTE {

// Source confidence: corroborated
inline shvi_status SET_ATTRIBUTE_BASE_RANK(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_attributeIndex,
    int32_t arg_newValue) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xA2B82B1AA25ED1FD), arg_ped, arg_attributeIndex,
        arg_newValue);
}

// Source confidence: corroborated
inline shvi_status GET_ATTRIBUTE_RANK(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_attributeIndex,
    int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD6FBF21F5B371DC1), out, arg_ped,
        arg_attributeIndex);
}

}  // namespace shvi::natives::ATTRIBUTE

namespace shvi::natives::AUDIO {

// Source confidence: corroborated
inline shvi_status DOES_PLAYER_VEH_HAVE_RADIO(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0045375EEF69681D), out);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_FOR_NULL_CONV_PED(
    shvi_context* context, int32_t arg_p0, uint32_t arg_hash1,
    shvi::natives::Entity arg_entity) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0CC9F90A76D49547), arg_p0, arg_hash1, arg_entity);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_CONVERSATIONS_PERSIST(
    shvi_context* context, bool arg_b0, bool arg_p0, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x13832A0BA744C884), arg_b0, arg_p0, arg_p1);
}

// Source confidence: corroborated
inline shvi_status SET_IS_SCRIPTED_SPEECH_DISABLED(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_disabled) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1CEEAF1D4D21C514), arg_ped, arg_disabled);
}

// Source confidence: corroborated
inline shvi_status IS_SCRIPTED_SPEECH_PLAYING(
    shvi_context* context, shvi::natives::Ped arg_p0, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x338F7B0B33655E72), out, arg_p0);
}

// Source confidence: corroborated
inline shvi_status REMOVE_ENTITY_FROM_AUDIO_MIX_GROUP(
    shvi_context* context, shvi::natives::Entity arg_entity, float arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x3BE0D15FE714B730), arg_entity, arg_p1);
}

// Source confidence: corroborated
inline shvi_status GET_MUSIC_PLAYTIME(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3BEBAF84185F2DC2), out);
}

// Source confidence: corroborated
inline shvi_status GET_PLAYER_RADIO_STATION_INDEX(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3F95236C1750883B), out);
}

// Source confidence: corroborated
inline shvi_status ACTIVATE_AUDIO_SLOWMO_MODE(shvi_context* context, int32_t arg_mode) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x45D148872FEFFA2D), arg_mode);
}

// Source confidence: corroborated
inline shvi_status SET_SIREN_WITH_NO_DRIVER(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4691430DE010F97C), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status DEACTIVATE_AUDIO_SLOWMO_MODE(shvi_context* context, int32_t arg_mode) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4CD9D3A92239CA2A), arg_mode);
}

// Source confidence: corroborated
inline shvi_status ADD_ENTITY_TO_AUDIO_MIX_GROUP(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_groupName,
    float arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x6601767FEAC68C54), arg_entity, arg_groupName,
        arg_p2);
}

// Source confidence: corroborated
inline shvi_status IS_AMBIENT_SPEECH_PLAYING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x66F840526F8D374B), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SKIP_RADIO_FORWARD(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x71D163DA92244226));
}

// Source confidence: corroborated
inline shvi_status IS_SCRIPTED_CONVERSATION_LOADED(
    shvi_context* context, int32_t arg_convoRoot, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x858898C820F2AB41), out, arg_convoRoot);
}

// Source confidence: corroborated
inline shvi_status SKIP_TO_NEXT_SCRIPTED_CONVERSATION_LINE(
    shvi_context* context, int32_t arg_p0) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x859E14FF699C0194), arg_p0);
}

// Source confidence: corroborated
inline shvi_status CANCEL_ALL_POLICE_REPORTS(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x898F4E904B06F050));
}

// Source confidence: corroborated
inline shvi_status STOP_CURRENT_PLAYING_SPEECH(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x907E26F2862D0F19), arg_ped, arg_p1);
}

// Source confidence: corroborated
inline shvi_status PAUSE_SCRIPTED_CONVERSATION(
    shvi_context* context, int32_t arg_p0, bool arg_p1, bool arg_p2, bool arg_p3,
    bool arg_p4) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9328D4ED7ACF5288), arg_p0, arg_p1, arg_p2, arg_p3,
        arg_p4);
}

// Source confidence: corroborated
inline shvi_status ENABLE_STALL_WARNING_SOUNDS(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9808304D3EA6F829), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status IS_ANY_SPEECH_PLAYING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA05C61368D6F8DCA), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status STOP_SCRIPTED_CONVERSATION(
    shvi_context* context, int32_t arg_p0, bool arg_p1, bool arg_p2, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xACBAA14528621104), out, arg_p0, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status GET_NUM_UNLOCKED_RADIO_STATIONS(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xAF1FE2180E9DF134), out);
}

// Source confidence: corroborated
inline shvi_status SET_AMBIENT_ZONE_STATE(
    shvi_context* context, int32_t arg_zoneName, bool arg_p1, bool arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xAFF7A1B9425F81A6), arg_zoneName, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status AUDIO_IS_MUSIC_PLAYING(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB01105C17BA003C5), out);
}

// Source confidence: corroborated
inline shvi_status IS_RADIO_RETUNING(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB5DEB19A5EAE58C6), out);
}

// Source confidence: corroborated
inline shvi_status ADD_PED_TO_CONVERSATION(
    shvi_context* context, int32_t arg_index, shvi::natives::Ped arg_ped, int32_t arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xBBC6A9186A260B43), arg_index, arg_ped, arg_p2);
}

// Source confidence: corroborated
inline shvi_status IS_SCRIPTED_CONVERSATION_PLAYING(
    shvi_context* context, int32_t arg_p0, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD099E30AE1338986), out, arg_p0);
}

// Source confidence: corroborated
inline shvi_status UNLOCK_MISSION_NEWS_STORY(
    shvi_context* context, int32_t arg_newsStory) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xDB74D23E4E9A5483), arg_newsStory);
}

// Source confidence: corroborated
inline shvi_status CLEAR_CONVERSATION_HISTORY(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE34E91B0CC2AE07F));
}

// Source confidence: corroborated
inline shvi_status IS_PED_IN_CURRENT_CONVERSATION(
    shvi_context* context, int32_t arg_p0, shvi::natives::Ped arg_ped, bool arg_p2,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE70BFDF3FB616C80), out, arg_p0, arg_ped, arg_p2);
}

// Source confidence: corroborated
inline shvi_status SET_HORN_ENABLED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF7A6B2F189297C3E), arg_vehicle, arg_toggle);
}

}  // namespace shvi::natives::AUDIO

namespace shvi::natives::CAM {

// Source confidence: corroborated
inline shvi_status IS_SCREEN_FADING_IN(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x005D10DBF313339C), out);
}

// Source confidence: corroborated
inline shvi_status IS_GAMEPLAY_CAM_LOOKING_BEHIND(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x02FB2A5D701F2DB0), out);
}

// Source confidence: corroborated
inline shvi_status IS_SCREEN_FADED_IN(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0430B50DC8065BD9), out);
}

// Source confidence: corroborated
inline shvi_status IS_SPHERE_VISIBLE(
    shvi_context* context, shvi::natives::Vector3 arg_coords, float arg_radius,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x05D67639D16BE4A0), out, arg_coords, arg_radius);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status SET_CAM_FAR_CLIP(
    shvi_context* context, shvi::natives::Cam arg_cam, float arg_farClip) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x09CFDEEEA1CD7E84), arg_cam, arg_farClip);
}

// Source confidence: corroborated
inline shvi_status IS_INTERPOLATING_FROM_SCRIPT_CAMS(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x138F8EF9DAEDBE35), out);
}

// Source confidence: corroborated
inline shvi_status GET_FINAL_RENDERED_CAM_COORD(
    shvi_context* context, shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x13D4BE90ACAD1FDA), out);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status DETACH_CAM(shvi_context* context, shvi::natives::Cam arg_cam) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x14AA6AA9FA4BE224), arg_cam);
}

// Source confidence: corroborated
// Xbox PE: signed 32-bit handle result in one VM cell.
inline shvi_status CREATE_CAMERA(
    shvi_context* context, uint32_t arg_camHash, bool arg_p1, shvi::natives::Cam& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x15B993B9A8320786), out, arg_camHash, arg_p1);
}

// Source confidence: corroborated
inline shvi_status IS_SCREEN_FADING_OUT(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x184772FFFD0C6410), out);
}

// Source confidence: corroborated
inline shvi_status RENDER_SCRIPT_CAMS(
    shvi_context* context, bool arg_render, bool arg_ease, int32_t arg_easeTime, bool arg_p3,
    bool arg_p4, int32_t arg_renderingFlags) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1B6BD1B0CCD7EE98), arg_render, arg_ease,
        arg_easeTime, arg_p3, arg_p4, arg_renderingFlags);
}

// Source confidence: corroborated
inline shvi_status IS_SCREEN_FADED_OUT(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x20D007B80AB8D37F), out);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status DESTROY_CAM(
    shvi_context* context, shvi::natives::Cam arg_cam, bool arg_bScriptHostCam) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x2802AEBAB1981F49), arg_cam, arg_bScriptHostCam);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status IS_CAM_SHAKING(
    shvi_context* context, shvi::natives::Cam arg_cam, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x28CDFEA6D114BFD4), out, arg_cam);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status SHAKE_CAM(
    shvi_context* context, shvi::natives::Cam arg_cam, int32_t arg_type,
    float arg_amplitude) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x2FAF2B180658430A), arg_cam, arg_type,
        arg_amplitude);
}

// Source confidence: corroborated
inline shvi_status STOP_RENDERING_SCRIPT_CAMS_USING_CATCH_UP(
    shvi_context* context, bool arg_render, float arg_p1, int32_t arg_p2, bool arg_p3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x30F1AEAC73838008), arg_render, arg_p1, arg_p2,
        arg_p3);
}

// Source confidence: corroborated
inline shvi_status GET_GAMEPLAY_CAM_FOV(shvi_context* context, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x311391AF095691A5), out);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status IS_CAM_RENDERING(
    shvi_context* context, shvi::natives::Cam arg_cam, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3AC92C60BBEA0759), out, arg_cam);
}

// Source confidence: corroborated
inline shvi_status SET_GAMEPLAY_CAM_SHAKE_AMPLITUDE(
    shvi_context* context, float arg_amplitude) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x3B5BB7C7A8F1CA0A), arg_amplitude);
}

// Source confidence: corroborated
inline shvi_status IS_AIM_CAM_ACTIVE(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x46F61F889670BA90), out);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status SET_CAM_PARAMS(
    shvi_context* context, shvi::natives::Cam arg_cam, shvi::natives::Vector3 arg_pos,
    shvi::natives::Vector3 arg_rot, float arg_fieldOfView, int32_t arg_p8, int32_t arg_graphType1,
    int32_t arg_graphType2, int32_t arg_rotationOrder, bool arg_p12, bool arg_p13) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x47C2B2F55B844000), arg_cam, arg_pos, arg_rot,
        arg_fieldOfView, arg_p8, arg_graphType1, arg_graphType2, arg_rotationOrder, arg_p12,
        arg_p13);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status IS_CAM_INTERPOLATING(
    shvi_context* context, shvi::natives::Cam arg_cam, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x55E842D4A87070E3), out, arg_cam);
}

// Source confidence: corroborated
inline shvi_status GET_GAMEPLAY_CAM_RELATIVE_PITCH(shvi_context* context, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x57FC07D866552144), out);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status SET_CAM_CONTROLS_MINI_MAP_HEADING(
    shvi_context* context, shvi::natives::Cam arg_cam, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x59FFED67E470C31A), arg_cam, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status IS_GAMEPLAY_CAM_SHAKING(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x5F5B241015B3A0B5), out);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status SET_CAM_COORD(
    shvi_context* context, shvi::natives::Cam arg_cam, shvi::natives::Vector3 arg_pos,
    bool arg_b2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x611B6219061182BE), arg_cam, arg_pos, arg_b2);
}

// Source confidence: corroborated
inline shvi_status STOP_GAMEPLAY_CAM_SHAKING(shvi_context* context, bool arg_p0) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x6F049A061F21BC2D), arg_p0);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status SET_CAM_FOV(
    shvi_context* context, shvi::natives::Cam arg_cam, float arg_fieldOfView) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x77262BD6D89991A6), arg_cam, arg_fieldOfView);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0, 1.
inline shvi_status SET_CAM_ACTIVE_WITH_INTERP(
    shvi_context* context, shvi::natives::Cam arg_camTo, shvi::natives::Cam arg_camFrom,
    int32_t arg_duration, int32_t arg_easeLocation, int32_t arg_easeRotation) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x783E537074EA51D6), arg_camTo, arg_camFrom,
        arg_duration, arg_easeLocation, arg_easeRotation);
}

// Source confidence: corroborated
inline shvi_status GET_FINAL_RENDERED_CAM_ROT(
    shvi_context* context, int32_t arg_rotationOrder, shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x7A22D9359FD97A42), out, arg_rotationOrder);
}

// Source confidence: corroborated
inline shvi_status IS_INTERPOLATING_TO_SCRIPT_CAMS(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x82BEAB87BC5462A5), out);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status DOES_CAM_EXIST(
    shvi_context* context, shvi::natives::Cam arg_cam, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x89B028FBEAC52BA8), out, arg_cam);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status SET_CAM_NEAR_CLIP(
    shvi_context* context, shvi::natives::Cam arg_cam, float arg_nearClip) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x8D59EC9B56DBFD7D), arg_cam, arg_nearClip);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status STOP_CAM_SHAKING(
    shvi_context* context, shvi::natives::Cam arg_cam, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x8F99EB4F48733B4B), arg_cam, arg_p1);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status SET_CAM_MOTION_BLUR_STRENGTH(
    shvi_context* context, shvi::natives::Cam arg_cam, float arg_strength) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9BE7E061BA0276EC), arg_cam, arg_strength);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status SET_CAM_ACTIVE(
    shvi_context* context, shvi::natives::Cam arg_cam, bool arg_active) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9EC7FF3778D6A435), arg_cam, arg_active);
}

// Source confidence: corroborated
inline shvi_status GET_GAMEPLAY_CAM_ROT(
    shvi_context* context, int32_t arg_rotationOrder, shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA7D6A859FDAD2D4A), out, arg_rotationOrder);
}

// Source confidence: corroborated
inline shvi_status SHAKE_GAMEPLAY_CAM(
    shvi_context* context, int32_t arg_shakeName, float arg_intensity) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xAFADFAD6264CE4B9), arg_shakeName, arg_intensity);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status ATTACH_CAM_TO_PED_BONE(
    shvi_context* context, shvi::natives::Cam arg_cam, shvi::natives::Ped arg_ped,
    int32_t arg_boneIndex, shvi::natives::Vector3 arg_coords, bool arg_heading) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB3FCDB35203E1B5B), arg_cam, arg_ped,
        arg_boneIndex, arg_coords, arg_heading);
}

// Source confidence: corroborated
inline shvi_status IS_FIRST_PERSON_AIM_CAM_ACTIVE(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB4913DED09CECB3A), out);
}

// Source confidence: corroborated
inline shvi_status IS_GAMEPLAY_CAM_RENDERING(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB7CB1BED799F158E), out);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status STOP_CAM_POINTING(shvi_context* context, shvi::natives::Cam arg_cam) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xCA838E0E35E4CF5C), arg_cam);
}

// Source confidence: corroborated
inline shvi_status IS_CINEMATIC_CAM_RENDERING(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xCE552407408387F8), out);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status ALLOW_MOTION_BLUR_DECAY(
    shvi_context* context, shvi::natives::Cam arg_cam, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD1FA2EF6BD12A94F), arg_cam, arg_p1);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status GET_CAM_COORD(
    shvi_context* context, shvi::natives::Cam arg_cam, shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD560FCBB94ED0EE3), out, arg_cam);
}

// Source confidence: corroborated
// Xbox PE: signed 32-bit handle result in one VM cell.
inline shvi_status CREATE_CAMERA_WITH_PARAMS(
    shvi_context* context, uint32_t arg_camHash, shvi::natives::Vector3 arg_pos,
    shvi::natives::Vector3 arg_rot, float arg_fov, bool arg_p8, int32_t arg_p9,
    shvi::natives::Cam& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD81D29F467466460), out, arg_camHash, arg_pos,
        arg_rot, arg_fov, arg_p8, arg_p9);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status GET_CAM_ROT(
    shvi_context* context, shvi::natives::Cam arg_cam, int32_t arg_rotationOrder,
    shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xDAB18776640694A8), out, arg_cam,
        arg_rotationOrder);
}

// Source confidence: corroborated
inline shvi_status GET_FINAL_RENDERED_CAM_FOV(shvi_context* context, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE1AF7095FB508868), out);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status POINT_CAM_AT_COORD(
    shvi_context* context, shvi::natives::Cam arg_cam, shvi::natives::Vector3 arg_coords) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE3C5BF3D6B74C6CB), arg_cam, arg_coords);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status IS_CAM_ACTIVE(
    shvi_context* context, shvi::natives::Cam arg_cam, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE7EF47199C103381), out, arg_cam);
}

// Source confidence: corroborated
inline shvi_status GET_GAMEPLAY_CAM_COORD(
    shvi_context* context, shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF467A691A6ACDFDF), out);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status SET_CAM_ROT(
    shvi_context* context, shvi::natives::Cam arg_cam, shvi::natives::Vector3 arg_rot,
    int32_t arg_rotationOrder, bool arg_b3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF52878E69C20597E), arg_cam, arg_rot,
        arg_rotationOrder, arg_b3);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status GET_CAM_FOV(
    shvi_context* context, shvi::natives::Cam arg_cam, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF594F09F7EFE2CD5), out, arg_cam);
}

// Source confidence: corroborated
inline shvi_status GET_GAMEPLAY_CAM_RELATIVE_HEADING(shvi_context* context, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xFB7667553B540AC9), out);
}

}  // namespace shvi::natives::CAM

namespace shvi::natives::CLOCK {

// Source confidence: verified-high
inline shvi_status SET_CLOCK_TIME(
    shvi_context* context, int32_t arg_hour, int32_t arg_minute, int32_t arg_second,
    bool arg_b3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x04D21127C5AD3A60), arg_hour, arg_minute,
        arg_second, arg_b3);
}

// Source confidence: corroborated
inline shvi_status ADVANCE_CLOCK_TIME_TO(
    shvi_context* context, int32_t arg_hour, int32_t arg_minute, int32_t arg_second) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1772F4E2FE7B8AF5), arg_hour, arg_minute,
        arg_second);
}

// Source confidence: verified-high
inline shvi_status GET_CLOCK_DAY_OF_MONTH(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3ABB7F5A20D02869), out);
}

// Source confidence: verified-high
inline shvi_status GET_CLOCK_HOURS(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3D4E6E6637D30DF7), out);
}

// Source confidence: verified-high
inline shvi_status GET_CLOCK_MINUTES(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x47DC2440B1E9DDCE), out);
}

// Source confidence: corroborated
inline shvi_status PAUSE_CLOCK(shvi_context* context, bool arg_toggle, bool arg_unused) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x6D40C881B2E5A6F3), arg_toggle, arg_unused);
}

// Source confidence: verified-high
inline shvi_status GET_CLOCK_YEAR(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x73B5B7451EC9235D), out);
}

// Source confidence: verified-medium
inline shvi_status GET_CLOCK_DAY_OF_WEEK(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x804CFF89B22FD2B3), out);
}

// Source confidence: verified-high
inline shvi_status GET_CLOCK_MONTH(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x86154E53D2BB1703), out);
}

// Source confidence: corroborated
inline shvi_status ADD_TO_CLOCK_TIME(
    shvi_context* context, int32_t arg_hours, int32_t arg_minutes, int32_t arg_seconds) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x88FE2CC95483DAE3), arg_hours, arg_minutes,
        arg_seconds);
}

// Source confidence: corroborated
inline shvi_status GET_MILLISECONDS_PER_GAME_MINUTE(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x9AFE13AD1B3472ED), out);
}

// Source confidence: verified-high
inline shvi_status GET_CLOCK_SECONDS(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x9D4A0F7F49EFE541), out);
}

// Source confidence: corroborated
inline shvi_status SET_CLOCK_DATE(
    shvi_context* context, int32_t arg_day, int32_t arg_month, int32_t arg_year) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xA9D6BE1DFD52CF6D), arg_day, arg_month, arg_year);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_CLOCK_EPOCH_SECONDS(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xED1BC94D87027417), out);
}

}  // namespace shvi::natives::CLOCK

namespace shvi::natives::DATAFILE {

// Source confidence: corroborated
inline shvi_status PARSEDDATA_IS_FILE_LOADED(
    shvi_context* context, int32_t arg_fileHandle, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2B9FD3899FC53CA0), out, arg_fileHandle);
}

}  // namespace shvi::natives::DATAFILE

namespace shvi::natives::DEBUG {

// Source confidence: verified-medium
inline shvi_status PRINTBOOL(shvi_context* context, bool arg_b0) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x62632AEC5980F4FC), arg_b0);
}

// Source confidence: verified-medium
inline shvi_status PRINTFLOAT(shvi_context* context, float arg_f0) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9610EA9C780FFA36), arg_f0);
}

// Source confidence: verified-medium
inline shvi_status PRINTVECTOR(shvi_context* context, shvi::natives::Vector3 arg_vec0) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xBF463411DC335470), arg_vec0);
}

// Source confidence: verified-medium
inline shvi_status PRINTINT(shvi_context* context, int32_t arg_i0) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xCF25848518D1DCB4), arg_i0);
}

}  // namespace shvi::natives::DEBUG

namespace shvi::natives::DECORATOR {

// Source confidence: corroborated
inline shvi_status DECOR_IS_REGISTERED_AS_TYPE(
    shvi_context* context, int32_t arg_propertyName, int32_t arg_type, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3F960D8D8DCAAD87), out, arg_propertyName,
        arg_type);
}

// Source confidence: corroborated
inline shvi_status DECOR_REMOVE(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_propertyName,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x85F775E2D4580A78), out, arg_entity,
        arg_propertyName);
}

// Source confidence: corroborated
inline shvi_status DECOR_GET_INT(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_propertyName,
    int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x889D0264BB249D8D), out, arg_entity,
        arg_propertyName);
}

// Source confidence: corroborated
inline shvi_status DECOR_GET_BOOL(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_propertyName,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x8E544E68210C0E4F), out, arg_entity,
        arg_propertyName);
}

// Source confidence: corroborated
inline shvi_status DECOR_REGISTER(
    shvi_context* context, int32_t arg_propertyName, int32_t arg_type) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB1C3C94CF4DAC29B), arg_propertyName, arg_type);
}

// Source confidence: corroborated
inline shvi_status DECOR_EXIST_ON(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_propertyName,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xCB9B2320262E3240), out, arg_entity,
        arg_propertyName);
}

}  // namespace shvi::natives::DECORATOR

namespace shvi::natives::DLC {

// Source confidence: corroborated
inline shvi_status GET_IS_LOADING_SCREEN_ACTIVE(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6F9A64F38E2B40A7), out);
}

}  // namespace shvi::natives::DLC

namespace shvi::natives::ENTITY {

// Source confidence: corroborated
inline shvi_status SET_CAN_AUTO_VAULT_ON_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x057706287F9B98BB), arg_entity, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_PROOFS(
    shvi_context* context, shvi::natives::Entity arg_entity, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x05EF7715930F2528), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_DYNAMIC(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x09931CBB0403BB8C), arg_entity, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_SHOULD_FREEZE_WAITING_ON_COLLISION(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x09FD360B8BF34B0C), arg_entity, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_IS_ANIMAL(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0BAB99D665EFF0E3), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_CAN_BE_DAMAGED(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0D0FFA028A20618C), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_ONLY_DAMAGED_BY_RELATIONSHIP_GROUP(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_p1,
    uint32_t arg_relationshipGroup) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0F522EFB93E0955D), arg_entity, arg_p1,
        arg_relationshipGroup);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_LOAD_COLLISION_FLAG(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x12B7F8D164611CE5), arg_entity, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_ATTACHED_TO_ANY_PED(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x12D3576537BEEAC2), out, arg_entity);
}

// Source confidence: verified-high
inline shvi_status GET_ENTITY_HEALTH(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x158C3F087DC97878), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_VISIBLE_TO_SCRIPT(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x1880CDE50DEC38DB), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_DEAD(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x18AFB44582A4E077), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status HAS_ENTITY_BEEN_DAMAGED_BY_ANY_VEHICLE(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x219A3BDC96A283D9), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_WAITING_FOR_WORLD_COLLISION(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x23CEEE22A1E33D17), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_ON_SCREEN(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x272487E09EC3EA2A), out, arg_entity);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_ENTITY_BONE_POSITION_PACKED(
    shvi_context* context, shvi::natives::Entity arg_entity0, int32_t arg_i1,
    shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x27306B56B7FA2D4E), out, arg_entity0, arg_i1);
}

// Source confidence: corroborated
inline shvi_status FREEZE_ENTITY_POSITION(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x294E68AB82610485), arg_entity, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_UPRIGHT(
    shvi_context* context, shvi::natives::Entity arg_entity, float arg_angle, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2B04D9A709095027), out, arg_entity, arg_angle);
}

// Source confidence: corroborated
inline shvi_status DOES_ENTITY_BELONG_TO_THIS_SCRIPT(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x341ECCCD9DD4E67F), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_VISIBLE(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x37B27ED0E86B4B03), arg_entity, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_BONE_INDEX_BY_NAME(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_boneName,
    int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3893EDB145357016), out, arg_entity, arg_boneName);
}

// Source confidence: corroborated
inline shvi_status HAS_ENTITY_COLLIDED_WITH_ANYTHING(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x38B06F0020E78AE1), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status HAS_ENTITY_CLEAR_LOS_TO_COORD(
    shvi_context* context, shvi::natives::Entity arg_entity, shvi::natives::Vector3 arg_coords,
    bool arg_b2, bool arg_flags, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x394591B3F36240B7), out, arg_entity, arg_coords,
        arg_b2, arg_flags);
}

// Source confidence: verified-medium
inline shvi_status SET_ENTITY_INVINCIBLE(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x3BD903475A3C78C9), arg_entity, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_CARRIABLE_ENTITY_STATE(
    shvi_context* context, shvi::natives::Entity arg_entity, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3C9102249E6EBDF6), out, arg_entity);
}

// Source confidence: verified-medium
inline shvi_status GET_ENTITY_ROTATION(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_rotationOrder,
    shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3CD34B701F635079), out, arg_entity,
        arg_rotationOrder);
}

// Source confidence: corroborated
inline shvi_status DETACH_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_dynamic,
    bool arg_collision) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4071352C9B321629), arg_entity, arg_dynamic,
        arg_collision);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_ATTACHED(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x40A63F48119529C5), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_CAN_BE_DAMAGED(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x46F179E0F2F92ADD), arg_entity, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_POPULATION_TYPE(
    shvi_context* context, shvi::natives::Entity arg_entity, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x492847A4521D779D), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status DOES_ENTITY_HAVE_PHYSICS(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x4D5F4AE35AED4C0E), out, arg_entity);
}

// Source confidence: verified-high
inline shvi_status GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(
    shvi_context* context, shvi::natives::Entity arg_entity, shvi::natives::Vector3 arg_offset,
    shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x4F1ED7B7E7660CD7), out, arg_entity, arg_offset);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_IN_WATER(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x53BB98DC221A3EDA), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status DOES_ENTITY_HAVE_DRAWABLE(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x5650E9B5DFB780F2), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_LOD_DIST(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_value) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x58378840A04BF80F), arg_entity, arg_value);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_PLAYING_ANIM(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_animDict,
    int32_t arg_animName, int32_t arg_taskFlag, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x593B6EB7211B62A3), out, arg_entity, arg_animDict,
        arg_animName, arg_taskFlag);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_SPEED(
    shvi_context* context, shvi::natives::Entity arg_entity, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x5ACC207E04945AEF), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_TYPE(
    shvi_context* context, shvi::natives::Entity arg_entity, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x5B994B1F68096953), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_AN_OBJECT(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x5C8A0210F5D85AB9), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_HAS_GRAVITY(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5EF7C058F31248D7), arg_entity, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_STATIC(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x5F09479E79B97520), out, arg_entity);
}

// Source confidence: verified-medium
inline shvi_status GET_ENTITY_HEIGHT_ABOVE_GROUND(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_b1, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x5F709C16F2C4A451), out, arg_entity, arg_b1);
}

// Source confidence: corroborated
inline shvi_status PLACE_ENTITY_ON_GROUND_PROPERLY(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_p1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6188D2D66A786EC4), out, arg_entity, arg_p1);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_ANIM_CURRENT_TIME(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_animDict,
    int32_t arg_animName, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x61D7758C9D8ADFC7), out, arg_entity, arg_animDict,
        arg_animName);
}

// Source confidence: corroborated
inline shvi_status IS_MAP_ENTITY_PINNED(shvi_context* context, int32_t arg_p0, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6AB078F6E00BBE28), out, arg_p0);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_ATTACHED_TO_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_from, shvi::natives::Entity arg_to,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6B68FAC1EAB5C3AD), out, arg_from, arg_to);
}

// Source confidence: verified-medium
inline shvi_status GET_ENTITY_COORDS(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_alive,
    shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6C660BB25792A0F9), out, arg_entity, arg_alive);
}

// Source confidence: verified-medium
inline shvi_status SET_ENTITY_HEALTH(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_healthAmount,
    shvi::natives::Entity arg_entityKilledBy, bool arg_b3, bool arg_b4) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x742054EA53D89812), arg_entity, arg_healthAmount,
        arg_entityKilledBy, arg_b3, arg_b4);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_ATTACHED_TO(
    shvi_context* context, shvi::natives::Entity arg_entity, shvi::natives::Entity& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x75A99B7EA928EC77), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_CAN_BE_DAMAGED_BY_RELATIONSHIP_GROUP(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_bCanBeDamaged,
    uint32_t arg_relGroup) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x79B61FEAF10E504E), arg_entity, arg_bCanBeDamaged,
        arg_relGroup);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_MAX_HEALTH(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_value) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x7A68274AE9918309), arg_entity, arg_value);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_OCCLUDED(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x7B9BA9DBEBFE7717), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_NOWEAPONDECALS(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x7C4165E239B1A688), arg_entity, arg_p1);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_NO_COLLISION_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity1, shvi::natives::Entity arg_entity2,
    bool arg_thisFrameOnly) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x7DDC3C721FC840F9), arg_entity1, arg_entity2,
        arg_thisFrameOnly);
}

// Source confidence: corroborated
inline shvi_status HAS_ENTITY_BEEN_DAMAGED_BY_ANY_OBJECT(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x7F32DC598C4489C7), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_VISIBLE(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x805BFB3500369134), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_ATTACHED_TO_ANY_OBJECT(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x870FE54CCF93E09E), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_PROOFS(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_proofsBitset,
    bool arg_specialFlag) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9076F4470511F663), arg_entity, arg_proofsBitset,
        arg_specialFlag);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_VELOCITY(
    shvi_context* context, shvi::natives::Entity arg_entity,
    shvi::natives::Vector3 arg_coords) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x91692E90E3664484), arg_entity, arg_coords);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_HEADING(
    shvi_context* context, shvi::natives::Entity arg_entity, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x91D0AAF83DCF226A), out, arg_entity);
}

// Source confidence: verified-high
inline shvi_status GET_ENTITY_MAX_HEALTH(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_p1, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x92E8F3C3EA28A89F), out, arg_entity, arg_p1);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_SPEED_VECTOR(
    shvi_context* context, shvi::natives::Vector3 arg_vec0, bool arg_relative,
    shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x95BE623A0D24F67E), out, arg_vec0, arg_relative);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_A_VEHICLE(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA03313B33C26950B), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status SCRIPT_OVERRIDE_ENTITY_LOOT_TABLE_PERMANENT(
    shvi_context* context, shvi::natives::Entity arg_entity, uint32_t arg_lootTable,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA1F17A1773FC3294), out, arg_entity,
        arg_lootTable);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_FORWARD_VECTOR(
    shvi_context* context, shvi::natives::Entity arg_entity, shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA44F6468DBED263F), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status APPLY_FORCE_TO_ENTITY_CENTER_OF_MASS(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_forceType,
    shvi::natives::Vector3 arg_coords, bool arg_p5, bool arg_isDirectionRel, bool arg_isForceRel,
    bool arg_p8) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xACCB24C8CE258313), arg_entity, arg_forceType,
        arg_coords, arg_p5, arg_isDirectionRel, arg_isForceRel, arg_p8);
}

// Source confidence: corroborated
inline shvi_status HAS_COLLISION_LOADED_AROUND_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xAD4630A3414E9FF6), out, arg_entity);
}

// Source confidence: verified-medium
inline shvi_status GET_ENTITY_UPRIGHT_VALUE(
    shvi_context* context, shvi::natives::Entity arg_entity, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xAE9F3C41A9C67419), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_ALPHA(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB050D415E44AFE9D), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status CLEAR_ENTITY_LAST_DAMAGE_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB23102F044E65382), arg_entity);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_A_MISSION_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB24B442EEC7E6F09), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_TOUCHING_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity, shvi::natives::Entity arg_targetEntity,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB3C37BDC65DCFB59), out, arg_entity,
        arg_targetEntity);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_IN_AIR(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB68DFF497791C813), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_COMPLETELY_DISABLE_COLLISION(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_toggle,
    bool arg_keepPhysics) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB7EC78A51FA7F137), arg_entity, arg_toggle,
        arg_keepPhysics);
}

// Source confidence: corroborated
inline shvi_status RESET_ENTITY_ALPHA(
    shvi_context* context, shvi::natives::Entity arg_entity) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB88626548BB4610B), arg_entity);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_HEADING(
    shvi_context* context, shvi::natives::Entity arg_entity, float arg_heading) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xBA3B9AE430D463F9), arg_entity, arg_heading);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_IS_TARGET_PRIORITY(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xBB34DE76F5A2E8F3), arg_entity, arg_p1);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_HEIGHT(
    shvi_context* context, shvi::natives::Entity arg_entity, shvi::natives::Vector3 arg_coords,
    bool arg_atTop, bool arg_inWorldCoords, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xBB8B4C8AD6921437), out, arg_entity, arg_coords,
        arg_atTop, arg_inWorldCoords);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_UPSIDEDOWN(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xBE5526B5EF621C25), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status HAS_ANIM_EVENT_FIRED(
    shvi_context* context, shvi::natives::Entity arg_entity, uint32_t arg_actionHash,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xBFA0B5F8A7AE33B7), out, arg_entity,
        arg_actionHash);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_SUBMERGED_LEVEL(
    shvi_context* context, shvi::natives::Entity arg_entity, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xC02617CEB5883C08), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status FORCE_ENTITY_AI_AND_ANIMATION_UPDATE(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC2B0E577B36169B8), arg_entity, arg_p1);
}

// Source confidence: corroborated
inline shvi_status GET_WORLD_POSITION_OF_ENTITY_BONE(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_boneIndex,
    shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xCB97E35A7D305AF1), out, arg_entity,
        arg_boneIndex);
}

// Source confidence: corroborated
inline shvi_status APPLY_FORCE_TO_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_forceFlags,
    shvi::natives::Vector3 arg_coords, shvi::natives::Vector3 arg_off, int32_t arg_boneIndex,
    bool arg_isDirectionRel, bool arg_ignoreUpVec, bool arg_isForceRel, bool arg_p12,
    bool arg_p13) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xCCC0F63B0EA170A2), arg_entity, arg_forceFlags,
        arg_coords, arg_off, arg_boneIndex, arg_isDirectionRel, arg_ignoreUpVec, arg_isForceRel,
        arg_p12, arg_p13);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_ONLY_DAMAGED_BY_PLAYER(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xCF6A2BCFB8CA6797), arg_entity, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_ATTACHED_TO_ANY_VEHICLE(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD18C98B6ED2091F2), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status DOES_ENTITY_EXIST(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD1F0E9882BD42914), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_A_PED(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD225B15A307E896E), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status HAS_ENTITY_BEEN_DAMAGED_BY_ANY_PED(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD2AD278166CB163B), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status HAS_ENTITY_CLEAR_LOS_TO_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity1, shvi::natives::Entity arg_entity2,
    bool arg_b2, bool arg_traceType, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD2DC5E5303200848), out, arg_entity1, arg_entity2,
        arg_b2, arg_traceType);
}

// Source confidence: verified-high
inline shvi_status GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS(
    shvi_context* context, shvi::natives::Entity arg_entity, shvi::natives::Vector3 arg_pos,
    shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD3651963B68394E5), out, arg_entity, arg_pos);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_LOD_DIST(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD56B797C20DBF2F3), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_CAN_BE_TARGETED_WITHOUT_LOS(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD7B2F04892F60CD1), arg_entity, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_ALPHA(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_alphaLevel,
    bool arg_skin) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE2618458F20896D4), arg_entity, arg_alphaLevel,
        arg_skin);
}

// Source confidence: corroborated
inline shvi_status HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity1, shvi::natives::Entity arg_entity2,
    bool arg_p2, bool arg_p3, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xEEBC537984918413), out, arg_entity1, arg_entity2,
        arg_p2, arg_p3);
}

// Source confidence: corroborated
inline shvi_status GET_ENTITY_COLLISION_DISABLED(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF0BA562555D0522C), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_COLLISION(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_b1, bool arg_toggle,
    bool arg_keepPhysics) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF6BAC47309907DF6), arg_entity, arg_b1, arg_toggle,
        arg_keepPhysics);
}

// Source confidence: corroborated
inline shvi_status SET_CAN_CLIMB_ON_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF706C3B3DB512D59), arg_entity, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_ENTITY_AS_MISSION_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_bScriptHostObject,
    bool arg_bGrabFromOtherScript) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF7D1A79123E63D77), arg_entity,
        arg_bScriptHostObject, arg_bGrabFromOtherScript);
}

// Source confidence: verified-medium
inline shvi_status SET_ENTITY_COORDS(
    shvi_context* context, shvi::natives::Entity arg_entity, shvi::natives::Vector3 arg_vec1,
    bool arg_xAxis, bool arg_yAxis, bool arg_zAxis, bool arg_clearArea, float arg_f6) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF9F5FD94F97BC258), arg_entity, arg_vec1,
        arg_xAxis, arg_yAxis, arg_zAxis, arg_clearArea, arg_f6);
}

}  // namespace shvi::natives::ENTITY

namespace shvi::natives::EVENT {

// Source confidence: corroborated
inline shvi_status SET_DECISION_MAKER(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_name) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x3224705B751D067E), arg_ped, arg_name);
}

// Source confidence: corroborated
inline shvi_status SET_DECISION_MAKER_TO_DEFAULT(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x7C7049199463A3C7), arg_ped);
}

// Source confidence: corroborated
inline shvi_status REMOVE_SHOCKING_EVENT_SPAWN_BLOCKING_AREAS(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9ADBDF3A24DB6FDE));
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status REMOVE_SHOCKING_EVENT(
    shvi_context* context, shvi::natives::ScrHandle arg_event, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xAC5CBAA61744C33D), out, arg_event);
}

// Source confidence: corroborated
inline shvi_status REMOVE_ALL_SHOCKING_EVENTS_OF_TYPE(
    shvi_context* context, uint32_t arg_eventType, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xAC7B6F4BEE778C22), arg_eventType, arg_p1);
}

// Source confidence: corroborated
inline shvi_status SUPPRESS_SHOCKING_EVENTS_NEXT_FRAME(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB1B1B1967B66B052));
}

// Source confidence: corroborated
inline shvi_status REMOVE_ALL_SHOCKING_EVENTS(shvi_context* context, bool arg_p0) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD546F23B2B85E973), arg_p0);
}

// Source confidence: corroborated
inline shvi_status IS_SHOCKING_EVENT_IN_SPHERE(
    shvi_context* context, int32_t arg_eventType, shvi::natives::Vector3 arg_coords,
    float arg_radius, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF9F29CAB624B81E9), out, arg_eventType, arg_coords,
        arg_radius);
}

}  // namespace shvi::natives::EVENT

namespace shvi::natives::FIRE {

// Source confidence: corroborated
inline shvi_status GET_NUMBER_OF_FIRES_IN_RANGE(
    shvi_context* context, shvi::natives::Vector3 arg_coords, float arg_radius,
    int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0519E1F7069E8439), out, arg_coords, arg_radius);
}

// Source confidence: corroborated
inline shvi_status IS_EXPLOSION_IN_SPHERE(
    shvi_context* context, int32_t arg_explosionType, shvi::natives::Vector3 arg_coords,
    float arg_radius, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x27D3446F29D227B9), out, arg_explosionType,
        arg_coords, arg_radius);
}

// Source confidence: corroborated
inline shvi_status IS_ENTITY_ON_FIRE(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x31DA83C1E4283C8E), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status STOP_ENTITY_FIRE(
    shvi_context* context, shvi::natives::Entity arg_entity0, bool arg_p0, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x3BF3E1677C6F8AE2), arg_entity0, arg_p0, arg_p1);
}

// Source confidence: corroborated
inline shvi_status STOP_FIRE_IN_RANGE(
    shvi_context* context, shvi::natives::Vector3 arg_coords, float arg_radius) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x42BDE8F724C70DB8), arg_coords, arg_radius);
}

// Source confidence: corroborated
inline shvi_status START_ENTITY_FIRE(
    shvi_context* context, shvi::natives::Entity arg_entity, float arg_intensity,
    int32_t arg_boneIndex, int32_t arg_fireFlags) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5BB297DD3B238BE7), arg_entity, arg_intensity,
        arg_boneIndex, arg_fireFlags);
}

// Source confidence: corroborated
inline shvi_status ADD_EXPLOSION(
    shvi_context* context, shvi::natives::Vector3 arg_coords, int32_t arg_explosionType,
    float arg_damageScale, bool arg_isAudible, bool arg_isInvisible,
    float arg_cameraShake) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x6256DACF8290A709), arg_coords, arg_explosionType,
        arg_damageScale, arg_isAudible, arg_isInvisible, arg_cameraShake);
}

// Source confidence: corroborated
inline shvi_status ADD_EXPLOSION_WITH_USER_VFX(
    shvi_context* context, shvi::natives::Vector3 arg_coords, int32_t arg_explosionType,
    uint32_t arg_explosionFx, float arg_damageScale, bool arg_isAudible, bool arg_isInvisible,
    float arg_cameraShake) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC5985661AC45DA60), arg_coords, arg_explosionType,
        arg_explosionFx, arg_damageScale, arg_isAudible, arg_isInvisible, arg_cameraShake);
}

}  // namespace shvi::natives::FIRE

namespace shvi::natives::GRAPHICS {

// Source confidence: corroborated
inline shvi_status RESET_PARTICLE_FX_OVERRIDE(shvi_context* context, int32_t arg_name) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0818D210D8B4C254), arg_name);
}

// Source confidence: corroborated
inline shvi_status SET_TRANSITION_TIMECYCLE_MODIFIER(
    shvi_context* context, int32_t arg_modifierName, float arg_transition) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0B7E27F3006D85F6), arg_modifierName,
        arg_transition);
}

// Source confidence: corroborated
inline shvi_status REMOVE_DECALS_FROM_OBJECT(
    shvi_context* context, shvi::natives::Object arg_obj) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1FFECEBF04768D45), arg_obj);
}

// Source confidence: corroborated
inline shvi_status SET_PARTICLE_FX_LOOPED_FAR_CLIP_DIST(
    shvi_context* context, int32_t arg_ptfxHandle, float arg_range) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x25F5285564FB2B8E), arg_ptfxHandle, arg_range);
}

// Source confidence: corroborated
inline shvi_status CLEAR_TIMECYCLE_MODIFIER(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x29CB6E04F1C0B50D));
}

// Source confidence: corroborated
inline shvi_status ADD_PETROL_TRAIL_DECAL_INFO(
    shvi_context* context, shvi::natives::Vector3 arg_coords, float arg_p3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x2FC2D1758CCAB049), arg_coords, arg_p3);
}

// Source confidence: corroborated
inline shvi_status REMOVE_PARTICLE_FX_IN_RANGE(
    shvi_context* context, shvi::natives::Vector3 arg_coords, float arg_radius) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x359DC497784A6FA1), arg_coords, arg_radius);
}

// Source confidence: corroborated
inline shvi_status SET_PARTICLE_FX_LOOPED_OFFSETS(
    shvi_context* context, int32_t arg_ptfxHandle, shvi::natives::Vector3 arg_coords,
    shvi::natives::Vector3 arg_rot) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x36B017C42C5B56A0), arg_ptfxHandle, arg_coords,
        arg_rot);
}

// Source confidence: corroborated
inline shvi_status SET_TIMECYCLE_MODIFIER_STRENGTH(
    shvi_context* context, float arg_strength) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x3AB3C0C80248B363), arg_strength);
}

// Source confidence: corroborated
inline shvi_status USE_PARTICLE_FX_ASSET(shvi_context* context, int32_t arg_name) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x3DCB22ED5EF24F80), arg_name);
}

// Source confidence: corroborated
inline shvi_status SET_PARTICLE_FX_NON_LOOPED_ALPHA(
    shvi_context* context, float arg_alpha) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x58FD9315175CA6C7), arg_alpha);
}

// Source confidence: corroborated
inline shvi_status DISABLE_ENTITYMASK(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5C23C2F2A366875D));
}

// Source confidence: corroborated
inline shvi_status BEGIN_TAKE_HIGH_QUALITY_PHOTO(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x5FE4CB1E5EA4003F), out);
}

// Source confidence: corroborated
inline shvi_status SET_PARTICLE_FX_OVERRIDE(
    shvi_context* context, int32_t arg_oldAsset, int32_t arg_newAsset) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x6163816A418EE5E9), arg_oldAsset, arg_newAsset);
}

// Source confidence: corroborated
inline shvi_status SET_PARTICLE_FX_LOOPED_SCALE(
    shvi_context* context, int32_t arg_ptfxHandle, float arg_scale) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x672F6C48E561E3F2), arg_ptfxHandle, arg_scale);
}

// Source confidence: corroborated
inline shvi_status GET_TIMECYCLE_MODIFIER_INDEX(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6C1D4C2C58FAC6BD), out);
}

// Source confidence: corroborated
inline shvi_status END_PETROL_TRAIL_DECALS(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x6CC0C4A9F1ED9551));
}

// Source confidence: corroborated
inline shvi_status QUEUE_OPERATION_TO_CREATE_SORTED_LIST_OF_PHOTOS(
    shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x778CB5815BD120E1), out);
}

// Source confidence: corroborated
inline shvi_status ENABLE_ENTITYMASK(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x85AB03EB0552DC21));
}

// Source confidence: corroborated
inline shvi_status REMOVE_PARTICLE_FX(
    shvi_context* context, int32_t arg_ptfxHandle, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x863676D6BA6A670A), arg_ptfxHandle, arg_p1);
}

// Source confidence: corroborated
inline shvi_status SAVE_HIGH_QUALITY_PHOTO(
    shvi_context* context, bool arg_unused, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x8949756EA89C6027), out, arg_unused);
}

// Source confidence: corroborated
inline shvi_status GET_STATUS_OF_SAVE_HIGH_QUALITY_PHOTO(
    shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x8BF6DC7C2999C13C), out);
}

// Source confidence: corroborated
inline shvi_status GET_STATUS_OF_SORTED_LIST_OPERATION(
    shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x8BF742F34D776B32), out);
}

// Source confidence: corroborated
inline shvi_status SET_PARTICLE_FX_NON_LOOPED_COLOUR(
    shvi_context* context, float arg_r, float arg_g, float arg_b) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9A885CA49F47A412), arg_r, arg_g, arg_b);
}

// Source confidence: corroborated
inline shvi_status DOES_PARTICLE_FX_LOOPED_EXIST(
    shvi_context* context, int32_t arg_ptfxHandle, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x9E1770D5622A500A), out, arg_ptfxHandle);
}

// Source confidence: corroborated
inline shvi_status SET_PARTICLE_FX_LOOPED_COLOUR(
    shvi_context* context, int32_t arg_ptfxHandle, float arg_r, float arg_g, float arg_b,
    bool arg_p4) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9E39EF33DC678603), arg_ptfxHandle, arg_r, arg_g,
        arg_b, arg_p4);
}

// Source confidence: corroborated
inline shvi_status CREATE_TRACKED_POINT(shvi_context* context, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA839634604BFA34C), out);
}

// Source confidence: corroborated
inline shvi_status ADD_VEG_MODIFIER_SPHERE(
    shvi_context* context, shvi::natives::Vector3 arg_coords, float arg_radius, int32_t arg_modType,
    int32_t arg_flags, shvi::natives::Entity arg_entity4, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA88BA18B05AF086D), out, arg_coords, arg_radius,
        arg_modType, arg_flags, arg_entity4);
}

// Source confidence: corroborated
inline shvi_status START_PETROL_TRAIL_DECALS(
    shvi_context* context, int32_t arg_p0, float arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xAFB0FFCEB90DB929), arg_p0, arg_p1);
}

// Source confidence: corroborated
inline shvi_status ANIMPOSTFX_STOP_ALL(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB39B02DE99A9F5F2));
}

// Source confidence: corroborated
inline shvi_status SET_TRACKED_POINT_INFO(
    shvi_context* context, int32_t arg_point, shvi::natives::Vector3 arg_coords,
    float arg_radius) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xBFB2B0D309025C2B), arg_point, arg_coords,
        arg_radius);
}

// Source confidence: corroborated
inline shvi_status GET_STATUS_OF_TAKE_HIGH_QUALITY_PHOTO(
    shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xC334E8DAB5C258B3), out);
}

// Source confidence: corroborated
inline shvi_status FREE_MEMORY_FOR_HIGH_QUALITY_PHOTO(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC690FFD52BAAB827));
}

// Source confidence: corroborated
inline shvi_status REMOVE_DECAL(shvi_context* context, int32_t arg_decal) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD14F4477B658DFAA), arg_decal);
}

// Source confidence: corroborated
inline shvi_status SET_PARTICLE_FX_LOOPED_ALPHA(
    shvi_context* context, int32_t arg_ptfxHandle, float arg_alpha) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xDCB08FAB77879189), arg_ptfxHandle, arg_alpha);
}

// Source confidence: corroborated
inline shvi_status SET_TRANSITION_OUT_OF_TIMECYCLE_MODIFIER(
    shvi_context* context, float arg_strength) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xDF26AA2B44938F80), arg_strength);
}

// Source confidence: corroborated
inline shvi_status SET_SCRIPT_GFX_DRAW_ORDER(
    shvi_context* context, int32_t arg_drawOrder) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE374C7EB303387C6), arg_drawOrder);
}

// Source confidence: corroborated
inline shvi_status IS_TRACKED_POINT_VISIBLE(
    shvi_context* context, int32_t arg_point, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xEA604B72344FA945), out, arg_point);
}

// Source confidence: corroborated
inline shvi_status DESTROY_TRACKED_POINT(shvi_context* context, int32_t arg_point) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xEF6070E3C85A66DD), arg_point);
}

// Source confidence: corroborated
inline shvi_status DRAW_LIGHT_WITH_RANGE(
    shvi_context* context, shvi::natives::Vector3 arg_pos, int32_t arg_colorR, int32_t arg_colorG,
    int32_t arg_colorB, float arg_range, float arg_intensity) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF206D80B2D261FB3), arg_pos, arg_colorR,
        arg_colorG, arg_colorB, arg_range, arg_intensity);
}

// Source confidence: corroborated
inline shvi_status STOP_PARTICLE_FX_LOOPED(
    shvi_context* context, int32_t arg_ptfxHandle, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF774ECC4DD68F0C5), arg_ptfxHandle, arg_p1);
}

// Source confidence: corroborated
inline shvi_status REMOVE_DECALS_IN_RANGE(
    shvi_context* context, shvi::natives::Vector3 arg_coords, float arg_range) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xFD6FD4BF7921A605), arg_coords, arg_range);
}

}  // namespace shvi::natives::GRAPHICS

namespace shvi::natives::HUD {

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status SET_BLIP_COORDS(
    shvi_context* context, shvi::natives::Blip arg_blip, shvi::natives::Vector3 arg_pos,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x1DC2B631B0098B0A), out, arg_blip, arg_pos);
}

// Source confidence: corroborated
inline shvi_status BUSYSPINNER_IS_ON(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x209EC5DE7DC4084E), out);
}

// Source confidence: corroborated
inline shvi_status IS_WAYPOINT_ACTIVE(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3954A11BDFD4E440), out);
}

// Source confidence: corroborated
// Xbox PE: signed 32-bit handle result in one VM cell.
inline shvi_status GET_BLIP_FROM_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity, uint32_t arg_hash1,
    shvi::natives::Blip& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x4292902F92D3BE57), out, arg_entity, arg_hash1);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status GET_BLIP_COORDS(
    shvi_context* context, shvi::natives::Blip arg_blip, shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x684259FCDFE3CE68), out, arg_blip);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status SET_BLIP_SCALE(
    shvi_context* context, shvi::natives::Blip arg_blip, float arg_scale, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x84D05DA82C78BBE9), out, arg_blip, arg_scale);
}

// Source confidence: corroborated
inline shvi_status SET_MINIMAP_FOW_REVEAL_COORDINATE(
    shvi_context* context, shvi::natives::Vector3 arg_coords, uint32_t arg_p3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xA99134918CCB7BFD), arg_coords, arg_p3);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status DOES_BLIP_EXIST(
    shvi_context* context, shvi::natives::Blip arg_blip, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xBF7F4C4E327D05E8), out, arg_blip);
}

// Source confidence: corroborated
inline shvi_status TRIGGER_SONAR_BLIP(
    shvi_context* context, uint32_t arg_typeHash, float arg_x, float arg_y, float arg_z) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC3203F118D22BCD0), arg_typeHash, arg_x, arg_y,
        arg_z);
}

// Source confidence: corroborated
inline shvi_status SET_TEXT_RENDER_ID(shvi_context* context, int32_t arg_renderId) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD72A98A81AAF321E), arg_renderId);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status SET_BLIP_NAME_TO_PLAYER_NAME(
    shvi_context* context, shvi::natives::Blip arg_blip, int32_t arg_i1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE43D4BA6F6C22A5C), arg_blip, arg_i1);
}

// Source confidence: corroborated
inline shvi_status UNLOCK_MINIMAP_ANGLE(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE8643D5FAC8C2171));
}

// Source confidence: corroborated
inline shvi_status BUSYSPINNER_OFF(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF157B2F9A70BBE46));
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status SET_BLIP_SPRITE(
    shvi_context* context, shvi::natives::Blip arg_blip, uint32_t arg_hash, bool arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF812ADA38B08B2CD), arg_blip, arg_hash, arg_p2);
}

// Source confidence: corroborated
inline shvi_status SET_WAYPOINT_OFF(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xFDF2CBC60573BE17));
}

}  // namespace shvi::natives::HUD

namespace shvi::natives::INTERIOR {

// Source confidence: corroborated
// Xbox PE: signed 32-bit handle result in one VM cell.
inline shvi_status GET_INTERIOR_FROM_PRIMARY_VIEW(
    shvi_context* context, shvi::natives::Interior& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0EDA39AA4375D7E0), out);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status IS_INTERIOR_READY(
    shvi_context* context, shvi::natives::Interior arg_interior, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2BA240376BEA9F2D), out, arg_interior);
}

// Source confidence: corroborated
inline shvi_status CLEAR_ROOM_FOR_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4035EC575E89D2A4), arg_entity);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status PIN_INTERIOR_IN_MEMORY(
    shvi_context* context, shvi::natives::Interior arg_interior) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4097FE9742C2CC15), arg_interior);
}

// Source confidence: corroborated
inline shvi_status GET_KEY_FOR_ENTITY_IN_ROOM(
    shvi_context* context, shvi::natives::Entity arg_entity, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x61E0B9FCD8284908), out, arg_entity);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status UNPIN_INTERIOR(
    shvi_context* context, shvi::natives::Interior arg_interior) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x7EB09FAAF802E5F4), arg_interior);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 2.
inline shvi_status RETAIN_ENTITY_IN_INTERIOR(
    shvi_context* context, shvi::natives::Entity arg_entity,
    shvi::natives::Interior arg_interior) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xA0E940A3A429E98C), arg_entity, arg_interior);
}

// Source confidence: corroborated
// Xbox PE: signed 32-bit handle result in one VM cell.
inline shvi_status GET_INTERIOR_AT_COORDS(
    shvi_context* context, shvi::natives::Vector3 arg_coords,
    shvi::natives::Interior& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA3B96F8F322C9361), out, arg_coords);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status IS_VALID_INTERIOR(
    shvi_context* context, shvi::natives::Interior arg_interior, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA6086093FE83E4CE), out, arg_interior);
}

// Source confidence: corroborated
// Xbox PE: signed 32-bit handle result in one VM cell.
inline shvi_status GET_INTERIOR_FROM_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity,
    shvi::natives::Interior& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA89B909E4BE89767), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status IS_COLLISION_MARKED_OUTSIDE(
    shvi_context* context, shvi::natives::Vector3 arg_coords, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xAE81DA4D0D6EC694), out, arg_coords);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 2.
inline shvi_status FORCE_ROOM_FOR_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity, shvi::natives::Interior arg_interior,
    uint32_t arg_roomHashKey) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB36896BA43D65676), arg_entity, arg_interior,
        arg_roomHashKey);
}

// Source confidence: corroborated
// Xbox PE: signed 32-bit handle result in one VM cell.
inline shvi_status GET_INTERIOR_FROM_COLLISION(
    shvi_context* context, shvi::natives::Vector3 arg_coords,
    shvi::natives::Interior& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xDE705969AFAB2E5A), out, arg_coords);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status IS_INTERIOR_ENTITY_SET_ACTIVE(
    shvi_context* context, shvi::natives::Interior arg_interior, int32_t arg_entitySetName,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xEDA0A7BDCD7EF35D), out, arg_interior,
        arg_entitySetName);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status ACTIVATE_INTERIOR_ENTITY_SET(
    shvi_context* context, shvi::natives::Interior arg_interior, int32_t arg_entitySetName,
    int32_t arg_p2, bool arg_b3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xEE3128C6E8B2F554), arg_interior,
        arg_entitySetName, arg_p2, arg_b3);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status DEACTIVATE_INTERIOR_ENTITY_SET(
    shvi_context* context, shvi::natives::Interior arg_interior, int32_t arg_entitySetName,
    bool arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF85AE000CC47E5D3), arg_interior,
        arg_entitySetName, arg_p2);
}

}  // namespace shvi::natives::INTERIOR

namespace shvi::natives::ITEMDATABASE {

// Source confidence: corroborated
inline shvi_status ITEMDATABASE_IS_BUYABLE_AWARD_VALID(
    shvi_context* context, int32_t arg_i0, uint32_t arg_award, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xC05BDDEBB318ACDF), out, arg_i0, arg_award);
}

}  // namespace shvi::natives::ITEMDATABASE

namespace shvi::natives::ITEMSET {

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0, 1.
inline shvi_status REMOVE_FROM_ITEMSET(
    shvi_context* context, shvi::natives::ScrHandle arg_item,
    shvi::natives::ScrHandle arg_itemset) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4BD623DB3A455BCD), arg_item, arg_itemset);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status GET_ITEMSET_SIZE(
    shvi_context* context, shvi::natives::ScrHandle arg_itemset, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x539FE756AA0D1C8A), out, arg_itemset);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status IS_ITEMSET_VALID(
    shvi_context* context, shvi::natives::ScrHandle arg_itemset, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xAC10A3892CF89A2E), out, arg_itemset);
}

// Source confidence: corroborated
// Xbox PE: signed 32-bit handle result in one VM cell.
inline shvi_status CREATE_ITEMSET(
    shvi_context* context, bool arg_p0, shvi::natives::ScrHandle& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xCCDFF9A55E50E9F7), out, arg_p0);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status DESTROY_ITEMSET(
    shvi_context* context, shvi::natives::ScrHandle arg_itemset) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xEFAB646D8ED43960), arg_itemset);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 1.
// Xbox PE: signed 32-bit handle result in one VM cell.
inline shvi_status GET_INDEXED_ITEM_IN_ITEMSET(
    shvi_context* context, int32_t arg_index, shvi::natives::ScrHandle arg_itemset,
    shvi::natives::ScrHandle& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF05489EDD8A5D1D3), out, arg_index, arg_itemset);
}

}  // namespace shvi::natives::ITEMSET

namespace shvi::natives::LAW {

// Source confidence: corroborated
inline shvi_status NUM_CRIMES_SUPPRESSED(
    shvi_context* context, shvi::natives::Ped arg_player, uint32_t arg_crimeType,
    int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6E0B837F3F717FB3), out, arg_player,
        arg_crimeType);
}

// Source confidence: corroborated
inline shvi_status GET_WANTED_SCORE(
    shvi_context* context, shvi::natives::Ped arg_player, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB7E09B7422A029FE), out, arg_player);
}

// Source confidence: corroborated
inline shvi_status ARE_WITNESSES_ACTIVE(
    shvi_context* context, shvi::natives::Ped arg_player, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD7790B74961E7E88), out, arg_player);
}

}  // namespace shvi::natives::LAW

namespace shvi::natives::MAP {

// Source confidence: corroborated
// Xbox PE: signed 32-bit handle result in one VM cell.
inline shvi_status BLIP_ADD_FOR_COORDS(
    shvi_context* context, uint32_t arg_blipHash, shvi::natives::Vector3 arg_coords,
    shvi::natives::Blip& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x09692FFDAAB262AC), out, arg_blipHash, arg_coords);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status BLIP_ADD_MODIFIER(
    shvi_context* context, shvi::natives::Blip arg_blip, uint32_t arg_modifierHash,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x40E921D099D2C9B5), out, arg_blip,
        arg_modifierHash);
}

// Source confidence: corroborated
inline shvi_status RESET_MINIMAP_FOW(shvi_context* context, uint32_t arg_hash) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9388A28D14C34CC7), arg_hash);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status BLIP_REMOVE_MODIFIER(
    shvi_context* context, shvi::natives::Blip arg_blip, uint32_t arg_modifierHash,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xC2873E904FA62842), out, arg_blip,
        arg_modifierHash);
}

}  // namespace shvi::natives::MAP

namespace shvi::natives::MISC {

// Source confidence: verified-high
inline shvi_status SET_WEATHER_TYPE(
    shvi_context* context, uint32_t arg_weatherType, bool arg_p1, bool arg_p2, bool arg_transition,
    float arg_transitionTime, bool arg_b5, bool arg_p5) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x01F6A4A5A6E8B0E5), arg_weatherType, arg_p1,
        arg_p2, arg_transition, arg_transitionTime, arg_b5, arg_p5);
}

// Source confidence: corroborated
inline shvi_status GET_FRAME_COUNT(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x030EFF3E882056A7), out);
}

// Source confidence: corroborated
inline shvi_status GET_HEADING_FROM_VECTOR_2D(
    shvi_context* context, float arg_dx, float arg_dy, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x06D8E39DC72ADFD0), out, arg_dx, arg_dy);
}

// Source confidence: corroborated
inline shvi_status GET_NEXT_WEATHER_TYPE_HASH_NAME(shvi_context* context, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x09D5557CAEFDE2C9), out);
}

// Source confidence: corroborated
inline shvi_status SET_RANDOM_WEATHER_TYPE(
    shvi_context* context, bool arg_p0, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1354C38D91A58041), arg_p0, arg_p1);
}

// Source confidence: corroborated
inline shvi_status SET_WIND_SPEED(shvi_context* context, float arg_speed) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x23FB56602FF3D27D), arg_speed);
}

// Source confidence: corroborated
inline shvi_status IS_PROJECTILE_TYPE_WITHIN_DISTANCE(
    shvi_context* context, shvi::natives::Vector3 arg_coords, uint32_t arg_projectileHash,
    float arg_radius, bool arg_ownedByPlayer, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x26129B3B0AE36455), out, arg_coords,
        arg_projectileHash, arg_radius, arg_ownedByPlayer);
}

// Source confidence: corroborated
inline shvi_status IS_INCIDENT_VALID(
    shvi_context* context, int32_t arg_incidentId, bool arg_b1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2BEDDB95C60D4E45), out, arg_incidentId, arg_b1);
}

// Source confidence: corroborated
inline shvi_status HAS_BULLET_IMPACTED_IN_AREA(
    shvi_context* context, shvi::natives::Vector3 arg_coords, float arg_radius, bool arg_bIsPlayer,
    bool arg_bIsEntry, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x30BEE7EB3EAC1A43), out, arg_coords, arg_radius,
        arg_bIsPlayer, arg_bIsEntry);
}

// Source confidence: corroborated
inline shvi_status GET_SCRIPT_TIME_WITHIN_FRAME_IN_MICROSECONDS(
    shvi_context* context, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3A7999839CDE6897), out);
}

// Source confidence: corroborated
inline shvi_status GET_RAIN_LEVEL(shvi_context* context, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3ECFDDB46CE4A0B3), out);
}

// Source confidence: corroborated
inline shvi_status GET_PREV_WEATHER_TYPE_HASH_NAME(shvi_context* context, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x4358CD16B414BD51), out);
}

// Source confidence: corroborated
inline shvi_status GET_SYSTEM_TIME_STEP(shvi_context* context, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x51C501E3C0CE8D01), out);
}

// Source confidence: verified-high
inline shvi_status GET_GAME_TIMER(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x582C0998B0981713), out);
}

// Source confidence: corroborated
inline shvi_status SET_CURR_WEATHER_STATE(
    shvi_context* context, uint32_t arg_weatherType1, uint32_t arg_weatherType2,
    float arg_percentWeather2, bool arg_enabled) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5E2192A205C1C357), arg_weatherType1,
        arg_weatherType2, arg_percentWeather2, arg_enabled);
}

// Source confidence: corroborated
inline shvi_status IS_BULLET_IN_AREA(
    shvi_context* context, shvi::natives::Vector3 arg_coords, float arg_radius,
    bool arg_ownedByPlayer, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x788D286139AD02CF), out, arg_coords, arg_radius,
        arg_ownedByPlayer);
}

// Source confidence: corroborated
inline shvi_status REMOVE_DISPATCH_SPAWN_BLOCKING_AREA(
    shvi_context* context, int32_t arg_p0) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x797223A4B608AE09), arg_p0);
}

// Source confidence: corroborated
inline shvi_status GET_ANGLE_BETWEEN_2D_VECTORS(
    shvi_context* context, float arg_x1, float arg_y1, float arg_x2, float arg_y2,
    float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x79F684442F201E3B), out, arg_x1, arg_y1, arg_x2,
        arg_y2);
}

// Source confidence: corroborated
inline shvi_status GET_REAL_WORLD_TIME(shvi_context* context, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x7F4740FDD1FC90FB), out);
}

// Source confidence: corroborated
inline shvi_status SET_THIS_SCRIPT_CAN_BE_PAUSED(shvi_context* context, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x860915E7CDEAC891), arg_toggle);
}

// Source confidence: corroborated
inline shvi_status CLEAR_OVERRIDE_WEATHER(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9001C33C7F5C670E));
}

// Source confidence: corroborated
inline shvi_status DELETE_INCIDENT(shvi_context* context, int32_t arg_incidentId) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9551F511A302F0F2), arg_incidentId);
}

// Source confidence: corroborated
inline shvi_status FORCE_LIGHTNING_FLASH(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xAEF05F7FC9624A4D));
}

// Source confidence: corroborated
inline shvi_status SET_TIME_SCALE(shvi_context* context, float arg_timeScale) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xAF7AB7A9697D509F), arg_timeScale);
}

// Source confidence: corroborated
inline shvi_status IS_POSITION_OCCUPIED(
    shvi_context* context, shvi::natives::Vector3 arg_coords, float arg_range, bool arg_p4,
    bool arg_checkVehicles, bool arg_checkPeds, bool arg_p7, bool arg_p8,
    shvi::natives::Entity arg_ignoreEntity, bool arg_p10, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xBC7CEFEA7DA35C12), out, arg_coords, arg_range,
        arg_p4, arg_checkVehicles, arg_checkPeds, arg_p7, arg_p8, arg_ignoreEntity, arg_p10);
}

// Source confidence: corroborated
inline shvi_status GET_SNOW_LEVEL(shvi_context* context, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xBE41E8F6E1A28D8F), out);
}

// Source confidence: corroborated
inline shvi_status SET_GAME_PAUSED(shvi_context* context, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD74E21B50513F772), arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_RAIN(shvi_context* context, float arg_intensity) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD97CF029E6C203FA), arg_intensity);
}

// Source confidence: corroborated
inline shvi_status GET_SYSTEM_TIME(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE81CA5834180DDAB), out);
}

// Source confidence: verified-high
inline shvi_status GET_FRAME_TIME(shvi_context* context, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xEB31C3C7A18DFDD6), out);
}

// Source confidence: corroborated
inline shvi_status CLEAR_WEATHER_TYPE_PERSIST(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xECE1B51627A201A3));
}

// Source confidence: corroborated
inline shvi_status GET_WIND_SPEED(shvi_context* context, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xFBEEAF5B004818B1), out);
}

}  // namespace shvi::natives::MISC

namespace shvi::natives::OBJECT {

// Source confidence: corroborated
inline shvi_status DOES_PICKUP_OBJECT_EXIST(
    shvi_context* context, shvi::natives::Object arg_pickupObject, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0825515C26104924), out, arg_pickupObject);
}

// Source confidence: corroborated
inline shvi_status SET_PICKUP_NOT_LOOTABLE(
    shvi_context* context, shvi::natives::Entity arg_p0, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0DE5F3C56D17809F), arg_p0, arg_p1);
}

// Source confidence: corroborated
inline shvi_status ONLY_CLEAN_UP_OBJECT_WHEN_OUT_OF_RANGE(
    shvi_context* context, shvi::natives::Object arg_object) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0E606D855241B7F6), arg_object);
}

// Source confidence: corroborated
inline shvi_status SET_ACTIVATE_OBJECT_PHYSICS_AS_SOON_AS_IT_IS_UNFROZEN(
    shvi_context* context, shvi::natives::Object arg_object, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x106F150ABF9EC807), arg_object, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status PLACE_OBJECT_ON_GROUND_PROPERLY(
    shvi_context* context, shvi::natives::Object arg_object, bool arg_b1, bool arg_p1,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x11DF055CA757AF15), out, arg_object, arg_b1,
        arg_p1);
}

// Source confidence: corroborated
inline shvi_status SET_OBJECT_FORCE_VEHICLES_TO_AVOID(
    shvi_context* context, shvi::natives::Object arg_object, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x309B4C55880CC0D3), arg_object, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_OBJECT_ALLOW_LOW_LOD_BUOYANCY(
    shvi_context* context, shvi::natives::Object arg_object, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x34C22E2DB27629F8), arg_object, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_OBJECT_FRAGMENT_DAMAGE_HEALTH(
    shvi_context* context, shvi::natives::Object arg_object0, bool arg_p0, bool arg_p1,
    float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6472FA69490402F8), out, arg_object0, arg_p0,
        arg_p1);
}

// Source confidence: corroborated
inline shvi_status SET_FORCE_OBJECT_THIS_FRAME(
    shvi_context* context, shvi::natives::Vector3 arg_coords, float arg_p3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x791B61620AC7F7E6), arg_coords, arg_p3);
}

// Source confidence: corroborated
inline shvi_status PREVENT_COLLECTION_OF_PORTABLE_PICKUP(
    shvi_context* context, shvi::natives::Object arg_object, bool arg_p1, bool arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x91D6BFDC6D5104A0), arg_object, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status SET_OBJECT_TAKES_DAMAGE_FROM_COLLIDING_WITH_BUILDINGS(
    shvi_context* context, shvi::natives::Object arg_object, bool arg_enabled) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xAAEF5A2D1490E564), arg_object, arg_enabled);
}

// Source confidence: corroborated
inline shvi_status SET_OBJECT_TINT_INDEX(
    shvi_context* context, shvi::natives::Object arg_object, int32_t arg_tintIndex) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xACDB2FCC68E25FFA), arg_object, arg_tintIndex);
}

// Source confidence: corroborated
inline shvi_status HAS_OBJECT_BEEN_BROKEN(
    shvi_context* context, shvi::natives::Object arg_object, bool arg_p1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB633BC1D754048F3), out, arg_object, arg_p1);
}

// Source confidence: corroborated
inline shvi_status FIX_OBJECT_FRAGMENT(
    shvi_context* context, shvi::natives::Object arg_object) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB83742EA063E97EC), arg_object);
}

// Source confidence: corroborated
inline shvi_status SET_OBJECT_TARGETTABLE(
    shvi_context* context, shvi::natives::Object arg_object, bool arg_targettable) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF0A5027E758C6E96), arg_object, arg_targettable);
}

}  // namespace shvi::natives::OBJECT

namespace shvi::natives::PAD {

// Source confidence: corroborated
inline shvi_status SET_CONTROL_VALUE_NEXT_FRAME(
    shvi_context* context, int32_t arg_control, uint32_t arg_action, float arg_value,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x045C4FA1175DA798), out, arg_control, arg_action,
        arg_value);
}

// Source confidence: corroborated
inline shvi_status IS_CONTROL_RELEASED(
    shvi_context* context, int32_t arg_control, uint32_t arg_action, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0C7788229B711C18), out, arg_control, arg_action);
}

// Source confidence: corroborated
inline shvi_status SET_INPUT_EXCLUSIVE(
    shvi_context* context, int32_t arg_control, uint32_t arg_action) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x11D6124E121B891A), arg_control, arg_action);
}

// Source confidence: corroborated
inline shvi_status GET_CONTROL_UNBOUND_NORMAL(
    shvi_context* context, int32_t arg_control, uint32_t arg_action, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x13ADF63AA47B2F63), out, arg_control, arg_action);
}

// Source confidence: corroborated
inline shvi_status IS_CONTROL_JUST_RELEASED(
    shvi_context* context, int32_t arg_control, uint32_t arg_action, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x62C7BE19AF06BFDA), out, arg_control, arg_action);
}

// Source confidence: verified-high
inline shvi_status IS_CONTROL_PRESSED(
    shvi_context* context, int32_t arg_control, uint32_t arg_action, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6A8DA5B50C5DE432), out, arg_control, arg_action);
}

// Source confidence: corroborated
inline shvi_status GET_CONTROL_HOW_LONG_AGO(
    shvi_context* context, int32_t arg_control, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6D512745282DD0AA), out, arg_control);
}

// Source confidence: corroborated
inline shvi_status GET_CONTROL_VALUE(
    shvi_context* context, int32_t arg_control, uint32_t arg_action, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x9792D3D826A18617), out, arg_control, arg_action);
}

// Source confidence: corroborated
inline shvi_status STOP_CONTROL_SHAKE(shvi_context* context, int32_t arg_control) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xA1732372C73E95CF), arg_control);
}

// Source confidence: verified-high
inline shvi_status ENABLE_CONTROL_ACTION(
    shvi_context* context, int32_t arg_control, uint32_t arg_action,
    bool arg_enableRelatedActions) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xA29B3EAACAEDDFDA), arg_control, arg_action,
        arg_enableRelatedActions);
}

// Source confidence: corroborated
inline shvi_status GET_CONTROL_NORMAL(
    shvi_context* context, int32_t arg_control, uint32_t arg_action, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xACD84A9C13C36472), out, arg_control, arg_action);
}

// Source confidence: verified-high
inline shvi_status IS_CONTROL_JUST_PRESSED(
    shvi_context* context, int32_t arg_control, uint32_t arg_action, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE224B6D0A7FBE8EF), out, arg_control, arg_action);
}

// Source confidence: corroborated
inline shvi_status SET_CONTROL_SHAKE(
    shvi_context* context, int32_t arg_control, int32_t arg_duration,
    int32_t arg_frequency) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xECA72F2AB74C7793), arg_control, arg_duration,
        arg_frequency);
}

// Source confidence: corroborated
inline shvi_status IS_LOOK_INVERTED(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xED7FFEF28849EDAC), out);
}

// Source confidence: verified-high
inline shvi_status DISABLE_CONTROL_ACTION(
    shvi_context* context, int32_t arg_control, uint32_t arg_action,
    bool arg_disableRelatedActions) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF863094301664992), arg_control, arg_action,
        arg_disableRelatedActions);
}

}  // namespace shvi::natives::PAD

namespace shvi::natives::PATHFIND {

// Source confidence: corroborated
inline shvi_status IS_POINT_ON_ROAD(
    shvi_context* context, shvi::natives::Vector3 arg_coords, shvi::natives::Vehicle arg_vehicle,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x03AC94F6EDA40B54), out, arg_coords, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status GET_GPS_BLIP_ROUTE_LENGTH(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0A37557A444BA3C3), out);
}

// Source confidence: corroborated
inline shvi_status IS_VEHICLE_NODE_ID_VALID(
    shvi_context* context, int32_t arg_vehicleNodeId, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0B0F4C34A7D65FD5), out, arg_vehicleNodeId);
}

// Source confidence: corroborated
inline shvi_status GET_APPROX_HEIGHT_FOR_POINT(
    shvi_context* context, float arg_x, float arg_y, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x12754704D63DB404), out, arg_x, arg_y);
}

// Source confidence: corroborated
inline shvi_status GET_GPS_BLIP_ROUTE_FOUND(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x41605FF979625534), out);
}

// Source confidence: corroborated
inline shvi_status GET_APPROX_FLOOR_FOR_POINT(
    shvi_context* context, float arg_x, float arg_y, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB0D1AE7ACC9AEE5C), out, arg_x, arg_y);
}

// Source confidence: corroborated
inline shvi_status DOES_NAVMESH_BLOCKING_OBJECT_EXIST(
    shvi_context* context, int32_t arg_p0, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB4ECDC66F1514F24), out, arg_p0);
}

// Source confidence: corroborated
inline shvi_status SIMULATED_ROUTE_IS_LOADED(
    shvi_context* context, int32_t arg_p0, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xC3486628DBF6EAFB), out, arg_p0);
}

// Source confidence: corroborated
inline shvi_status ARE_ALL_NAVMESH_REGIONS_LOADED(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE6B5C5157BEA26A4), out);
}

}  // namespace shvi::natives::PATHFIND

namespace shvi::natives::PED {

// Source confidence: corroborated
inline shvi_status IS_INSTANTLY_FILL_PED_POPULATION_FINISHED(
    shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x01333AB0F11C0F28), out);
}

// Source confidence: corroborated
inline shvi_status GET_PED_COMBAT_MOVEMENT(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x03514C0A2156DBED), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status REMOVE_PED_FROM_GROUP(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x04EB943D128BFF80), arg_ped);
}

// Source confidence: corroborated
inline shvi_status FORCE_INSTANT_LEG_IK_SETUP(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0592F83B12C38952), arg_ped);
}

// Source confidence: corroborated
inline shvi_status REGISTER_TARGET(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped arg_targetPed,
    bool arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x05CB045DD0DA2651), arg_ped, arg_targetPed,
        arg_p2);
}

// Source confidence: corroborated
inline shvi_status DOES_GROUP_EXIST(
    shvi_context* context, shvi::natives::Entity arg_entity0, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x060BF4418394F3DD), out, arg_entity0);
}

// Source confidence: corroborated
inline shvi_status IS_PED_PERFORMING_MELEE_ACTION(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_p1, uint32_t arg_p2,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0667F0282335E6E2), out, arg_ped, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status SET_PED_CAN_BE_TARGETED_WHEN_INJURED(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x067870A89C73FC4F), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status IS_PED_ENTERING_ANY_TRANSPORT(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x06D92CB2E2B94BE8), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_VAULTING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0A8CF4A1EE838F2E), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_STOPPED(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0B475DEBACF6BB09), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_FALLING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0E3B205C046D5EFD), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status CLEAR_PED_DAMAGE_DECAL_BY_ZONE(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_p1, int32_t arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1033B5D5ADC38651), arg_ped, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status IS_PED_SITTING_IN_ANY_VEHICLE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x124601077D955A79), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status GET_PED_ACCURACY(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x1343F329C80B52A9), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_CAPSULE(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_value, bool arg_b2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x137CC21DC9B20A99), arg_ped, arg_value, arg_b2);
}

// Source confidence: corroborated
inline shvi_status SET_PED_GROUP_MEMBER_PASSENGER_INDEX(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_index) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x139430C3F4224726), arg_ped, arg_index);
}

// Source confidence: corroborated
inline shvi_status SET_PED_SHOULD_PLAY_FLEE_SCENARIO_EXIT(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    int32_t arg_lookIntensity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x13CCE58F11127050), out, arg_ped, arg_coords,
        arg_lookIntensity);
}

// Source confidence: corroborated
inline shvi_status GET_PED_SOURCE_OF_DEATH(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x147B8D736C3749B2), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status WAS_PED_KNOCKED_OUT(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x153112DE9E89808C), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x16F545DA2066C11A), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_PED_MAX_HEALTH(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x17CDB10CB8FF5BE9), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status WAS_PED_SKELETON_UPDATED(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x1F007AA6EE4B663E), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_USING_ACTION_MODE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1, int32_t arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1F04AC9828A5330A), arg_ped, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status SET_PED_SHOULD_PLAY_DIRECTED_NORMAL_SCENARIO_EXIT(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x1F7B846F1396CA14), out, arg_ped, arg_coords);
}

// Source confidence: corroborated
inline shvi_status IS_PED_TRYING_TO_ENTER_A_LOCKED_VEHICLE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x201A0973BB2D72A2), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_BEING_JACKED(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x20E676EC65B6801D), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_BEING_STEALTH_KILLED(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2163A20D79C4DC10), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_IS_IGNORED_BY_AUTO_OPEN_DOORS(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x2291AF73CC59F274), arg_ped, arg_p1);
}

// Source confidence: corroborated
inline shvi_status SET_AI_MELEE_WEAPON_DAMAGE_MODIFIER(
    shvi_context* context, float arg_modifier) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x22BE8DAB99B9F212), arg_modifier);
}

// Source confidence: corroborated
inline shvi_status GET_PED_COMBAT_RANGE(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2471D05F0626080D), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status CLEAR_PED_WETNESS(shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x255BC181638DF889), arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_READY_TO_RENDER(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x273014C35F437051), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status GET_VEHICLE_PED_IS_ENTERING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_b1,
    shvi::natives::Vehicle& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x27C85A0306D96E51), out, arg_ped, arg_b1);
}

// Source confidence: corroborated
inline shvi_status GET_SEAT_PED_IS_TRYING_TO_ENTER(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x29BE432D90B37A53), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status APPLY_DAMAGE_TO_PED(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_damageAmount, int32_t arg_p2,
    shvi::natives::Entity arg_entity3, bool arg_p3, uint32_t arg_weaponType) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x29C0E72B968EA831), arg_ped, arg_damageAmount,
        arg_p2, arg_entity3, arg_p3, arg_weaponType);
}

// Source confidence: corroborated
inline shvi_status GET_PED_AS_GROUP_LEADER(
    shvi_context* context, shvi::natives::Entity arg_entity0, shvi::natives::Ped& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2A016C13A3319724), out, arg_entity0);
}

// Source confidence: corroborated
inline shvi_status SET_ENABLE_HANDCUFFS(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1, bool arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x2A9ABD0520E5074A), arg_ped, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status IS_PED_IN_GROUP(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_b1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2B53008BA76E353A), out, arg_ped, arg_b1);
}

// Source confidence: corroborated
inline shvi_status SET_PED_WETNESS_HEIGHT(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_height) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x2DA8E55FBB349BB8), arg_ped, arg_height);
}

// Source confidence: corroborated
inline shvi_status RESET_AI_MELEE_WEAPON_DAMAGE_MODIFIER(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x2E29C3C0B91A9583));
}

// Source confidence: verified-descriptive
inline shvi_status VI_IS_PED_USABLE(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_allowFlags, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2E7315027B8AAD03), out, arg_ped, arg_allowFlags);
}

// Source confidence: corroborated
inline shvi_status IS_PED_USING_ACTION_MODE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2F7A08BAFF18CB97), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status CLEAR_RAGDOLL_BLOCKING_FLAGS(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_blockingFlag) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x302FF5B42792EFE0), arg_ped, arg_blockingFlag);
}

// Source confidence: corroborated
inline shvi_status GET_PED_AS_GROUP_MEMBER(
    shvi_context* context, shvi::natives::Entity arg_entity0, int32_t arg_memberNumber,
    shvi::natives::Ped& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x30DC1268AEBAAB7C), out, arg_entity0,
        arg_memberNumber);
}

// Source confidence: corroborated
inline shvi_status DISABLE_PED_INJURED_ON_GROUND_BEHAVIOUR(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x31DD415D8CC3782B), arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_SHOOTING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x32F80E5ECB9E97D7), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_DRIVER_AGGRESSIVENESS(
    shvi_context* context, shvi::natives::Ped arg_driver, float arg_aggressiveness) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x35EFB1C358CE09F7), arg_driver,
        arg_aggressiveness);
}

// Source confidence: corroborated
inline shvi_status GET_PED_CONFIG_FLAG(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_flagId, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x376D4AEC811ACEE7), out, arg_ped, arg_flagId);
}

// Source confidence: corroborated
inline shvi_status TIME_SINCE_PED_LAST_SHOT(
    shvi_context* context, shvi::natives::Ped arg_ped, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x38D4FA96D7A2C93A), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status REMOVE_SCENARIO_BLOCKING_AREA(
    shvi_context* context, int32_t arg_p0, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x391D6299CE2E948B), arg_p0, arg_p1);
}

// Source confidence: corroborated
inline shvi_status REMOVE_PED_FROM_MOUNT(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1, bool arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x3AE77C56ACC848DE), arg_ped, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status REGISTER_HATED_TARGETS_AROUND_PED(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_radius, bool arg_b2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x407CAB016DDD0CFF), arg_ped, arg_radius, arg_b2);
}

// Source confidence: corroborated
inline shvi_status SET_PED_CONFIG_FLAG(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_flagId,
    bool arg_value) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x40BE3B9CE6EC01B3), arg_ped, arg_flagId,
        arg_value);
}

// Source confidence: corroborated
inline shvi_status GET_PED_BONE_INDEX(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_boneId, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x41A551CEC0BD72F7), out, arg_ped, arg_boneId);
}

// Source confidence: corroborated
inline shvi_status GET_PED_MONEY(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x45784518C096EBA4), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_GRAVITY(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x495269F5600BB849), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status IS_PED_USING_THIS_SCENARIO(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity arg_entity1,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x4994306163ABFBE4), out, arg_ped, arg_entity1);
}

// Source confidence: corroborated
inline shvi_status GET_PED_IS_BEING_GRAPPLED(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x4A74FBEAC42030DA), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status GET_PED_GROUP_INDEX(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x4B18598A0E9D1ECC), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_BEING_STUNNED(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_p1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x4BEC7117B045331C), out, arg_ped, arg_p1);
}

// Source confidence: corroborated
inline shvi_status SET_PED_CAN_TELEPORT_TO_GROUP_LEADER(
    shvi_context* context, shvi::natives::Ped arg_pedHandle, shvi::natives::Entity arg_entity1,
    bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4C0DB9B8D1D0BDBF), arg_pedHandle, arg_entity1,
        arg_toggle);
}

// Source confidence: corroborated
inline shvi_status IS_PED_ON_FOOT(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x4C80A64DFE011982), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status GET_PED_CAUSE_OF_DEATH(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x4D2D23A6E9001BD5), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_ANY_HOSTILE_PED_NEAR_POINT(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    float arg_radius, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x4DAD90609788D24D), out, arg_ped, arg_coords,
        arg_radius);
}

// Source confidence: corroborated
inline shvi_status SET_PED_COMBAT_RANGE(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_combatRange) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4DC1B684C39F98B8), arg_ped, arg_combatRange);
}

// Source confidence: corroborated
inline shvi_status SET_GROUP_FORMATION(
    shvi_context* context, shvi::natives::Entity arg_entity0, int32_t arg_formationType) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x508173E131D0A03C), arg_entity0,
        arg_formationType);
}

// Source confidence: corroborated
inline shvi_status PLAY_FACIAL_ANIM(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_animName,
    int32_t arg_animDict) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5363FF121E19A357), arg_ped, arg_animName,
        arg_animDict);
}

// Source confidence: corroborated
inline shvi_status REMOVE_RELATIONSHIP_GROUP(
    shvi_context* context, uint32_t arg_groupHash) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x54C6C25D4945DBBB), arg_groupHash);
}

// Source confidence: corroborated
inline shvi_status IS_PED_HUMAN(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x566D8862467FF9E2), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SPAWNPOINTS_IS_SEARCH_FAILED(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x57F5E86D0BBA2172), out);
}

// Source confidence: corroborated
inline shvi_status WAS_PED_KILLED_BY_STEALTH(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x588E4FFF067FF55E), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_PLAYS_HEAD_ON_HORN_ANIM_WHEN_DIES_IN_VEHICLE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x58A512C26B26B40E), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status CLEAR_PED_ENV_DIRT(shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x597BAD5A9A7A26AA), arg_ped);
}

// Source confidence: corroborated
inline shvi_status CLEAR_PED_BLOOD_DAMAGE(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5A5BA7E8701DD98A), arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_MOVE_RATE_OVERRIDE(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_value) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5AF5C62EF7A407F0), arg_ped, arg_value);
}

// Source confidence: corroborated
inline shvi_status REGISTER_HATED_TARGETS_IN_AREA(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    float arg_radius, bool arg_b3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5C7123A3278C9102), arg_ped, arg_coords,
        arg_radius, arg_b3);
}

// Source confidence: corroborated
inline shvi_status HAS_MOTION_TYPE_ASSET_LOADED(
    shvi_context* context, uint32_t arg_nameHash, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x5E332FCB7AB4364E), out, arg_nameHash, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_SCENARIO_PED_DENSITY_MULTIPLIER_THIS_FRAME(
    shvi_context* context, float arg_multiplier) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5E3FC76785AA9EBC), arg_multiplier);
}

// Source confidence: corroborated
inline shvi_status SET_PED_FIRING_PATTERN(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_patternHash) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5ED52756653A880A), arg_ped, arg_patternHash);
}

// Source confidence: corroborated
inline shvi_status GET_JACK_TARGET(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6042CBD2AB795862), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_INTO_VEHICLE(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vehicle arg_vehicle,
    int32_t arg_seatIndex) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x61E3F9C208A4F29D), arg_ped, arg_vehicle,
        arg_seatIndex);
}

// Source confidence: corroborated
inline shvi_status SET_PED_COMBAT_MOVEMENT(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_combatMovement) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x65042FA8B2635EFF), arg_ped, arg_combatMovement);
}

// Source confidence: corroborated
inline shvi_status SET_PED_CAN_PLAY_AMBIENT_ANIMS(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x66DA58F19C8C2ECB), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_PED_SHOOT_RATE(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_shootRate) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x66F8AD239EB25FDD), arg_ped, arg_shootRate);
}

// Source confidence: corroborated
inline shvi_status GET_PED_BLACKBOARD_SCRIPT_INT(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_variableName,
    int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x67070F9848E46E4C), out, arg_ped,
        arg_variableName);
}

// Source confidence: corroborated
inline shvi_status SET_PED_TARGET_LOSS_RESPONSE(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_responseType) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x67DC25B5F8FC46F8), arg_ped, arg_responseType);
}

// Source confidence: corroborated
inline shvi_status GET_PED_GRAPPLE_STATE(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x68E5597FDCEE0EA2), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SPAWNPOINTS_IS_SEARCH_ACTIVE(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x69FFE0A1C398AF96), out);
}

// Source confidence: corroborated
inline shvi_status SPAWNPOINTS_CANCEL_SEARCH(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x6B8D5607011B5ABA));
}

// Source confidence: corroborated
inline shvi_status GET_CURRENT_TARGET_FOR_PED(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6BFF5F4A3299015D), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status GET_PED_BLACKBOARD_SCRIPT_BOOL(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_variableName,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6D246732B6ED201B), out, arg_ped,
        arg_variableName);
}

// Source confidence: corroborated
inline shvi_status SET_PED_SHOULD_PLAY_QUICK_SCENARIO_EXIT(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    int32_t arg_lookIntensity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6D68EE83B9C7FCBD), out, arg_ped, arg_coords,
        arg_lookIntensity);
}

// Source confidence: corroborated
inline shvi_status SPAWNPOINTS_START_SEARCH(
    shvi_context* context, shvi::natives::Vector3 arg_coords, float arg_width, float arg_p4,
    int32_t arg_spawnpointsFlag, float arg_p6, int32_t arg_duration, float arg_f6,
    float arg_p8) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x6F52AD9BD206FC73), arg_coords, arg_width, arg_p4,
        arg_spawnpointsFlag, arg_p6, arg_duration, arg_f6, arg_p8);
}

// Source confidence: corroborated
inline shvi_status COUNT_PEDS_IN_COMBAT_WITH_TARGET(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_flag, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x72FB8748ABF848D7), out, arg_ped, arg_flag);
}

// Source confidence: corroborated
inline shvi_status SET_GROUP_SEPARATION_RANGE(
    shvi_context* context, shvi::natives::Entity arg_entity0, float arg_separationRange) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x73011B1BBEFD387A), arg_entity0,
        arg_separationRange);
}

// Source confidence: corroborated
inline shvi_status IS_PED_A_PLAYER(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x73934974EDACB3CB), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_RELOADING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x739BA6AEDB4EFF39), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SPAWNPOINTS_GET_NUM_SEARCH_RESULTS(
    shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x73BB503D59CA3EE4), out);
}

// Source confidence: corroborated
inline shvi_status RESURRECT_PED(shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x74639FCA8E43717C), arg_ped);
}

// Source confidence: corroborated
inline shvi_status REMOVE_SCENARIO_BLOCKING_AREAS(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x756D65B62C8BFE28));
}

// Source confidence: corroborated
inline shvi_status REVIVE_INJURED_PED(shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x773266317275327C), arg_ped);
}

// Source confidence: corroborated
inline shvi_status APPLY_PED_DAMAGE_PACK(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_damagePackHash,
    float arg_damage, float arg_mult) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x7734F6C0B9206E78), arg_ped, arg_damagePackHash,
        arg_damage, arg_mult);
}

// Source confidence: corroborated
inline shvi_status IS_PED_DEAD_OR_DYING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_checkMeleeDeathFlags,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x7736AFC7CCE82124), out, arg_ped,
        arg_checkMeleeDeathFlags);
}

// Source confidence: corroborated
inline shvi_status IS_PED_FALLING_OVER(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x79213F09C1A6D2FB), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_MONEY(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_amount) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x797B3E4A563769F1), arg_ped, arg_amount);
}

// Source confidence: corroborated
inline shvi_status IS_PED_RUNNING_MOBILE_PHONE_TASK(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_b1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x7D0DA88AD501AD08), out, arg_ped, arg_b1);
}

// Source confidence: corroborated
inline shvi_status CAN_PED_SEE_PED_CACHED(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped arg_targetPed,
    uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x7D27C5CF626B8C34), out, arg_ped, arg_targetPed);
}

// Source confidence: corroborated
inline shvi_status SET_PED_RELATIONSHIP_GROUP_HASH(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_hash) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x7D62226D37F58B53), arg_ped, arg_hash);
}

// Source confidence: corroborated
inline shvi_status DETACH_CARRIABLE_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity, bool arg_p1, bool arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x7E308D8712FF28D0), arg_entity, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status IS_PED_USING_ANY_SCENARIO(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_b1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x7F07AEBCA854B5CF), out, arg_ped, arg_b1);
}

// Source confidence: corroborated
inline shvi_status SET_PED_SHOULD_PLAY_COMBAT_SCENARIO_EXIT(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    int32_t arg_lookIntensity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x81C4E1157FDF6D4F), out, arg_ped, arg_coords,
        arg_lookIntensity);
}

// Source confidence: corroborated
inline shvi_status GET_PED_PARACHUTE_STATE(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x833686498630267D), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_HEADING_TOWARDS_POSITION(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    float arg_p4, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x8346923F030C85BA), out, arg_ped, arg_coords,
        arg_p4);
}

// Source confidence: corroborated
inline shvi_status KNOCK_PED_OFF_VEHICLE(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x83D657BEBA443458), arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_SITTING_IN_VEHICLE(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vehicle arg_vehicle,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x86DCF03D57F755E2), out, arg_ped, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status SET_CORPSE_RAGDOLL_FRICTION(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x8794E410D8CADCC5), arg_ped, arg_p1);
}

// Source confidence: corroborated
inline shvi_status REMOVE_GROUP(shvi_context* context, shvi::natives::Entity arg_entity0) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x89508FAC714D096F), arg_entity0);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_PED_VITAL(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_index, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x8A0D044446E8FB87), out, arg_ped, arg_index);
}

// Source confidence: corroborated
inline shvi_status IS_PED_RESPONDING_TO_EVENT(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_eventType, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x8A378F979DA488B2), out, arg_ped, arg_eventType);
}

// Source confidence: corroborated
inline shvi_status IS_PED_MALE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x8B7745B99260A055), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_SPHERE_DEFENSIVE_AREA(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    float arg_radius, bool arg_p5, bool arg_p6, bool arg_p7) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x8C68B7FB62CEAE5C), arg_ped, arg_coords,
        arg_radius, arg_p5, arg_p6, arg_p7);
}

// Source confidence: corroborated
inline shvi_status SET_PED_LEG_IK_MODE(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_mode) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x900601423C690A47), arg_ped, arg_mode);
}

// Source confidence: corroborated
inline shvi_status IS_PED_DIVING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x901064EEAAD847DB), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_IK_TARGET(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_ikIndex,
    shvi::natives::Entity arg_entityLookAt, int32_t arg_boneLookAt,
    shvi::natives::Vector3 arg_offset, int32_t arg_p7, int32_t arg_blendInDuration,
    int32_t arg_blendOutDuration) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x903113263CD8863E), arg_ped, arg_ikIndex,
        arg_entityLookAt, arg_boneLookAt, arg_offset, arg_p7, arg_blendInDuration,
        arg_blendOutDuration);
}

// Source confidence: corroborated
inline shvi_status GET_PED_DEFENSIVE_AREA_POSITION(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1,
    shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x9226B32EC3F94787), out, arg_ped, arg_p1);
}

// Source confidence: corroborated
inline shvi_status SET_BLOCKING_OF_NON_TEMPORARY_EVENTS(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9268240B607556B2), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_PEDS_JACKER(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x93E1FB3064ED723C), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status RESET_PED_LAST_VEHICLE(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9572274444721730), arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_RAGDOLL_BLOCKING_FLAGS(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_blockingFlag) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x988D727BD996A138), arg_ped, arg_blockingFlag);
}

// Source confidence: corroborated
inline shvi_status IS_PED_IN_COMBAT(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped arg_target,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x9959D871B7A60E03), out, arg_ped, arg_target);
}

// Source confidence: corroborated
inline shvi_status SET_PED_AS_GROUP_MEMBER(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity arg_entity1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9A24CE4A60CB7F01), arg_ped, arg_entity1);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_PED_VITAL_MAX(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_index, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x9B2B5774602469A3), out, arg_ped, arg_index);
}

// Source confidence: corroborated
inline shvi_status GET_PED_RELATIONSHIP_GROUP_HASH(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x9D26A0FB82422FB7), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status CAN_PED_IN_COMBAT_SEE_TARGET(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped arg_target,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x9EF2F8DE152BD21C), out, arg_ped, arg_target);
}

// Source confidence: corroborated
inline shvi_status SET_ENABLE_BOUND_ANKLES(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xA3A703D13AD1F07A), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_PED_SWEAT(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_sweat) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xA69C82E0D84FBFA0), arg_ped, arg_sweat);
}

// Source confidence: corroborated
inline shvi_status IS_PED_RAGDOLL(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA7E3A4AAB81B1688), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_USING_SCENARIO_HASH(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_scenarioHash,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA837DD93CB2953EE), out, arg_ped,
        arg_scenarioHash);
}

// Source confidence: corroborated
inline shvi_status IS_PED_GETTING_INTO_A_VEHICLE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA8DDB87144F9D4D4), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_FATALLY_INJURED(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA912A57F27C6BAF8), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_CAN_RAGDOLL(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xA95AB1D54ED7C88F), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_PED_AS_GROUP_LEADER(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity arg_entity1,
    bool arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xAB9A0431D587E69F), arg_ped, arg_entity1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status CLEAR_PED_BLOOD_DAMAGE_BY_ZONE(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xABF7260BA91C4873), arg_ped, arg_p1);
}

// Source confidence: corroborated
inline shvi_status IS_PED_SWIMMING_UNDER_WATER(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xAC66D0CB3FDB7965), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_INVESTIGATING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xADB747C08A7C562C), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_SHOULD_PLAY_IMMEDIATE_SCENARIO_EXIT(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xADDBC5CF0E3FC5AC), arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_RELATIONSHIP_GROUP_DEFAULT_HASH(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_hash) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xAE786617524C0DF9), arg_ped, arg_hash);
}

// Source confidence: corroborated
inline shvi_status FORCE_PED_MOTION_STATE(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_motionStateHash,
    bool arg_shouldReset, int32_t arg_updateState, bool arg_forceAIPreCameraUpdate,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB0A8F2350D769A2F), out, arg_ped,
        arg_motionStateHash, arg_shouldReset, arg_updateState, arg_forceAIPreCameraUpdate);
}

// Source confidence: corroborated
inline shvi_status SET_PED_MAX_HEALTH(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_value) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB0CBE62C0A09C873), arg_ped, arg_value);
}

// Source confidence: corroborated
inline shvi_status SET_PED_SHOULD_PLAY_NORMAL_SCENARIO_EXIT(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB0D524675C56D663), arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_GROUP_FORMATION_SPACING(
    shvi_context* context, shvi::natives::Entity arg_entity0, float arg_x, float arg_y,
    float arg_z) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB3D736E9E262BAFF), arg_entity0, arg_x, arg_y,
        arg_z);
}

// Source confidence: corroborated
inline shvi_status IS_PED_CLIMBING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB74019DCAC1734B0), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_DEFENSIVE_AREA_ACTIVE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xBABEDDB8459C2601), out, arg_ped, arg_p1);
}

// Source confidence: corroborated
inline shvi_status GET_PED_BLACKBOARD_SCRIPT_FLOAT(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_variableName,
    float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xBACEE1485D602FF2), out, arg_ped,
        arg_variableName);
}

// Source confidence: corroborated
inline shvi_status SET_BLOCKING_OF_NON_TEMPORARY_EVENTS_FOR_AMBIENT_PEDS_THIS_FRAME(
    shvi_context* context, bool arg_p0) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xBB7A09AC66EE0B5D), arg_p0);
}

// Source confidence: corroborated
inline shvi_status IS_PED_RESPONDING_TO_THREAT(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xBCC0D32988ADA440), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_COMBAT_FLOAT(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_combatType,
    float arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xBE1267E300BE4B4E), arg_ped, arg_combatType,
        arg_p2);
}

// Source confidence: corroborated
inline shvi_status GET_PED_BONE_COORDS(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_boneId,
    shvi::natives::Vector3 arg_offset, shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xBF1794B1E83F8039), out, arg_ped, arg_boneId,
        arg_offset);
}

// Source confidence: verified-descriptive
inline shvi_status VI_SET_PED_VITAL(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_value,
    int32_t arg_index) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC3357AF4A6E5DEC9), arg_ped, arg_value, arg_index);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 2.
inline shvi_status FIND_ALL_ATTACHED_CARRIABLE_ENTITIES(
    shvi_context* context, shvi::natives::Ped arg_ped,
    shvi::natives::ItemSet arg_itemset) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC5BC713F4A53174D), arg_ped, arg_itemset);
}

// Source confidence: corroborated
inline shvi_status WAS_PED_KILLED_BY_TAKEDOWN(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xC638CB8380F71D9F), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_FLEEING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xC7E07B7D44331FF4), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_RELATIONSHIP_BETWEEN_GROUPS(
    shvi_context* context, int32_t arg_relationship, uint32_t arg_group1,
    uint32_t arg_group2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC8A5C85240DA1476), arg_relationship, arg_group1,
        arg_group2);
}

// Source confidence: corroborated
inline shvi_status SET_PED_COMBAT_ABILITY(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_abilityLevel) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC94D0257389DD3F2), arg_ped, arg_abilityLevel);
}

// Source confidence: corroborated
inline shvi_status KNOCK_OFF_PED_PROP(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1, bool arg_p2, bool arg_p3,
    bool arg_p4) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC99EA0B790287E95), arg_ped, arg_p1, arg_p2,
        arg_p3, arg_p4);
}

// Source confidence: corroborated
inline shvi_status IS_PED_GROUP_MEMBER(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity arg_entity1,
    bool arg_p2, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xCB98EE6E644FE1C7), out, arg_ped, arg_entity1,
        arg_p2);
}

// Source confidence: corroborated
inline shvi_status SPAWNPOINTS_IS_SEARCH_COMPLETE(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xCD5AC2445A790414), out);
}

// Source confidence: corroborated
inline shvi_status SET_PED_CAN_PLAY_GESTURE_ANIMS(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1, int32_t arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xCDFA7FDB450DF3AB), arg_ped, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status GET_PED_TIME_OF_DEATH(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xCEE51675E1677E84), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_CAN_HEAD_IK(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD3AACF233EE3E7F6), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_PED_DESIRED_HEADING(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_heading) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD557018F55A58131), arg_ped, arg_heading);
}

// Source confidence: corroborated
inline shvi_status SET_PED_MAX_TIME_UNDERWATER(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_value) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD7261ADD945BD73A), arg_ped, arg_value);
}

// Source confidence: corroborated
inline shvi_status IS_PED_IN_VEHICLE(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vehicle arg_vehicle,
    bool arg_b2, bool arg_b3, bool arg_atGetIn, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD86446245C11B5F8), out, arg_ped, arg_vehicle,
        arg_b2, arg_b3, arg_atGetIn);
}

// Source confidence: corroborated
inline shvi_status GET_SEAT_PED_IS_USING(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xDDD5FF1AB18934A8), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_JUMPING_OUT_OF_VEHICLE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xDFBB49C9BCC22001), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status CLEAR_FACIAL_IDLE_ANIM_OVERRIDE(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE114E7D08D9DA933), arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_IN_MELEE_COMBAT(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE152AEA6B1DF64D3), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_JACKING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE2049E25B51B006E), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_ACCURACY(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_accuracy) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE2B62149851047A3), arg_ped, arg_accuracy);
}

// Source confidence: corroborated
inline shvi_status IS_PED_IN_ANY_VEHICLE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_b1, bool arg_b2, bool arg_atGetIn,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE2DA35F466854298), out, arg_ped, arg_b1, arg_b2,
        arg_atGetIn);
}

// Source confidence: corroborated
inline shvi_status IS_PED_DOING_DRIVEBY(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE4070D404D3F7933), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_state) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE4B883B7859ACA96), arg_ped, arg_state);
}

// Source confidence: corroborated
inline shvi_status GET_VEHICLE_PED_IS_USING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_b1,
    shvi::natives::Vehicle& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE5D157829F6B52FE), out, arg_ped, arg_b1);
}

// Source confidence: corroborated
inline shvi_status GET_PED_RELATIONSHIP_GROUP_DEFAULT_HASH(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE84E1C71BD022F0F), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_CAN_PLAY_AMBIENT_BASE_ANIMS(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xEADAB8BFF14FA7A2), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_PED_CAN_ARM_IK(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xEC4B37BE93C4B292), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_MELEE_TARGET_FOR_PED(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xED6802C6E75C1611), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_SWIMMING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xED6A4B3D621CD89C), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status FORCE_PED_AI_AND_ANIMATION_UPDATE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1, bool arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xEDB7D5E5DDF7BC7F), arg_ped, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status GET_PED_IS_GRAPPLING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xEE449C98F1661C40), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status REMOVE_PED_DEFENSIVE_AREA(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xEF8BAF568B2B1FD7), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status CREATE_GROUP(
    shvi_context* context, int32_t arg_unused, shvi::natives::Entity& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF011E5C26FC8F141), out, arg_unused);
}

// Source confidence: corroborated
inline shvi_status SET_PED_KEEP_TASK(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF043FD1068E2C789), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status INSTANTLY_FILL_PED_POPULATION(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF06B837EB8A6338C));
}

// Source confidence: corroborated
inline shvi_status IS_PED_IN_PARACHUTE_FREE_FALL(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF0E3EDFF82317425), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status GET_RELATIONSHIP_BETWEEN_PEDS(
    shvi_context* context, shvi::natives::Ped arg_ped1, shvi::natives::Ped arg_ped2,
    uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF1508EDE145A52C5), out, arg_ped1, arg_ped2);
}

// Source confidence: corroborated
inline shvi_status SET_DRIVER_RACING_MODIFIER(
    shvi_context* context, shvi::natives::Ped arg_driver, float arg_modifier) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF15B4D68212A50A5), arg_driver, arg_modifier);
}

// Source confidence: corroborated
inline shvi_status IS_PED_GROUP_LEADER(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity arg_entity1,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF3E3D5CA78749769), out, arg_ped, arg_entity1);
}

// Source confidence: corroborated
inline shvi_status SET_PED_LASSO_HOGTIE_FLAG(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_flagId,
    bool arg_value) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF3E72068519FFBED), arg_ped, arg_flagId,
        arg_value);
}

// Source confidence: corroborated
inline shvi_status FORCE_PED_TO_OPEN_PARACHUTE(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF4B8DDDEE91BD17F), arg_ped);
}

// Source confidence: corroborated
inline shvi_status COUNT_PEDS_IN_COMBAT_WITH_TARGET_WITHIN_RADIUS(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    float arg_radius, int32_t arg_flag, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF54FF834CC94C2DF), out, arg_ped, arg_coords,
        arg_radius, arg_flag);
}

// Source confidence: corroborated
inline shvi_status IS_PED_FACING_PED(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped arg_otherPed,
    float arg_angle, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF5ABA55C28E9B624), out, arg_ped, arg_otherPed,
        arg_angle);
}

// Source confidence: corroborated
inline shvi_status SET_PED_WETNESS_ENABLED_THIS_FRAME(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF84ACFE64AB7A1B6), arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_COMBAT_ATTRIBUTES(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_attributeId,
    bool arg_enabled) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF86A1FE660886B8C), arg_ped, arg_attributeId,
        arg_enabled);
}

// Source confidence: corroborated
inline shvi_status SET_PED_MAX_TIME_IN_WATER(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_value) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF99DEEC2BC37AE96), arg_ped, arg_value);
}

// Source confidence: corroborated
inline shvi_status SET_PED_CAN_USE_AUTO_CONVERSATION_LOOKAT(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF9BCB98713B97913), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_COMBAT_FLOAT(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_p1, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xFAF7F6F5AD20075E), out, arg_ped, arg_p1);
}

// Source confidence: corroborated
inline shvi_status SET_DRIVER_ABILITY(
    shvi_context* context, shvi::natives::Ped arg_driver, float arg_ability) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xFBD03A3C4E6A0057), arg_driver, arg_ability);
}

// Source confidence: corroborated
inline shvi_status SET_CREATE_RANDOM_COPS(shvi_context* context, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xFDB2AC92EFD1974D), arg_toggle);
}

// Source confidence: corroborated
inline shvi_status IS_PED_JUMPING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xFF5F4068312543A6), out, arg_ped);
}

}  // namespace shvi::natives::PED

namespace shvi::natives::PERSCHAR {

// Source confidence: verified-descriptive
inline shvi_status VI_GET_PERSISTENT_CHARACTER(
    shvi_context* context, uint32_t arg_characterHash, shvi::natives::Entity& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xCFF4391AEED220A9), out, arg_characterHash);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_PERSCHAR_CHARACTER_HASH(
    shvi_context* context, shvi::natives::Entity arg_persChar, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE14D40F7F7B2B95D), out, arg_persChar);
}

}  // namespace shvi::natives::PERSCHAR

namespace shvi::natives::PHYSICS {

// Source confidence: corroborated
inline shvi_status ACTIVATE_PHYSICS(
    shvi_context* context, shvi::natives::Entity arg_entity) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0F1DF8CF8EFCEE52), arg_entity);
}

// Source confidence: corroborated
inline shvi_status GET_CGOFFSET(
    shvi_context* context, shvi::natives::Entity arg_entity, shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x585CC9ED7DEB5B4A), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status SET_DISABLE_BREAKING(
    shvi_context* context, shvi::natives::Object arg_object, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9DF182A4A313E57B), arg_object, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_DISABLE_FRAG_DAMAGE(
    shvi_context* context, shvi::natives::Object arg_object, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xDE3E9304FE45C512), arg_object, arg_toggle);
}

}  // namespace shvi::natives::PHYSICS

namespace shvi::natives::PLAYER {

// Source confidence: corroborated
inline shvi_status REPORT_POLICE_SPOTTED_PLAYER(
    shvi_context* context, shvi::natives::Ped arg_player, int32_t arg_i1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x05963394343308C0), arg_player, arg_i1);
}

// Source confidence: verified-high
inline shvi_status SET_MAX_WANTED_LEVEL(
    shvi_context* context, int32_t arg_maxWantedLevel) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x11DC91E6D75B42D3), arg_maxWantedLevel);
}

// Source confidence: corroborated
inline shvi_status SET_PLAYER_HEALTH_RECHARGE_MULTIPLIER(
    shvi_context* context, int32_t arg_i0, float arg_regenRate) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x14308F2177663DBB), arg_i0, arg_regenRate);
}

// Source confidence: corroborated
inline shvi_status SET_AIR_DRAG_MULTIPLIER_FOR_PLAYERS_VEHICLE(
    shvi_context* context, int32_t arg_i0, float arg_multiplier) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x17B625E9A259AFF0), arg_i0, arg_multiplier);
}

// Source confidence: corroborated
inline shvi_status GET_MAX_WANTED_LEVEL(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x1D4867B52FB3052E), out);
}

// Source confidence: corroborated
inline shvi_status SUPPRESS_CRIME_THIS_FRAME(
    shvi_context* context, shvi::natives::Ped arg_player, uint32_t arg_crimeType, int32_t arg_p2,
    int32_t arg_p3, int32_t arg_p4) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x2A828C7687AE881B), arg_player, arg_crimeType,
        arg_p2, arg_p3, arg_p4);
}

// Source confidence: corroborated
inline shvi_status GET_PLAYER_PED(
    shvi_context* context, int32_t arg_i0, shvi::natives::Ped& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2DFE46C8D8A0DAA1), out, arg_i0);
}

// Source confidence: corroborated
inline shvi_status RESET_PLAYER_ARREST_STATE(
    shvi_context* context, shvi::natives::Ped arg_player) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x3CE0E8AFED6E86CE), arg_player);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_PLAYERS_LAST_VEHICLE_B(
    shvi_context* context, shvi::natives::Entity& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x4696A1E656B0C1F5), out);
}

// Source confidence: corroborated
inline shvi_status RESET_PLAYER_INPUT_GAIT(shvi_context* context, int32_t arg_i0) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4D8B7D649E5D1135), arg_i0);
}

// Source confidence: corroborated
inline shvi_status SET_PLAYER_FORCED_AIM(
    shvi_context* context, int32_t arg_i0, bool arg_toggle, shvi::natives::Ped arg_ped,
    int32_t arg_p3, bool arg_b4, bool arg_p4) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x514D02F02A033E99), arg_i0, arg_toggle, arg_ped,
        arg_p3, arg_b4, arg_p4);
}

// Source confidence: verified-medium
inline shvi_status PLAYER_PED_ID(shvi_context* context, shvi::natives::Ped& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6471F11FF69D8A77), out);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_PLAYER_CHARACTER_HASH(
    shvi_context* context, int32_t arg_playerIndex, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6BB683FC651CCE47), out, arg_playerIndex);
}

// Source confidence: verified-medium
inline shvi_status CLEAR_PLAYER_WANTED_LEVEL(
    shvi_context* context, shvi::natives::Ped arg_player) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x6D738559B1B46693), arg_player);
}

// Source confidence: corroborated
inline shvi_status GET_WANTED_LEVEL_THRESHOLD(
    shvi_context* context, int32_t arg_wantedLevel, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x708270F8E4E5C4CA), out, arg_wantedLevel);
}

// Source confidence: corroborated
inline shvi_status RESET_WANTED_LEVEL_DIFFICULTY(
    shvi_context* context, shvi::natives::Ped arg_player) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x7174F351F9D2EB0E), arg_player);
}

// Source confidence: corroborated
inline shvi_status SET_EVERYONE_IGNORE_PLAYER(
    shvi_context* context, shvi::natives::Ped arg_player, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x76DA47ADCB9CF589), arg_player, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status IS_PLAYER_TELEPORT_ACTIVE(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x787C014AF7A11514), out);
}

// Source confidence: corroborated
inline shvi_status SET_PLAYER_SIMULATE_AIMING(
    shvi_context* context, int32_t arg_i0, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x7E33202D1FBB8210), arg_i0, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_ALL_NEUTRAL_RANDOM_PEDS_FLEE_THIS_FRAME(
    shvi_context* context, shvi::natives::Ped arg_player) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x8192C08DE98AD255), arg_player);
}

// Source confidence: corroborated
inline shvi_status IS_SPECIAL_ABILITY_ACTIVE(
    shvi_context* context, shvi::natives::Ped arg_player, int32_t arg_p1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x82569A0F4E9DDC34), out, arg_player, arg_p1);
}

// Source confidence: corroborated
inline shvi_status UPDATE_PLAYER_TELEPORT(
    shvi_context* context, int32_t arg_i0, bool arg_b1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x8D34043E3C6231B9), out, arg_i0, arg_b1);
}

// Source confidence: corroborated
inline shvi_status IS_PLAYER_PLAYING(shvi_context* context, int32_t arg_i0, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x93551A734004CA67), out, arg_i0);
}

// Source confidence: corroborated
inline shvi_status IS_PLAYER_FREE_AIMING_AT_ENTITY(
    shvi_context* context, int32_t arg_i0, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x978EC2DA73983EE3), out, arg_i0, arg_entity);
}

// Source confidence: corroborated
inline shvi_status IS_PLAYER_DEAD(shvi_context* context, int32_t arg_i0, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x98670C68D163C034), out, arg_i0);
}

// Source confidence: corroborated
inline shvi_status IS_SPECIAL_ABILITY_ENABLED(
    shvi_context* context, shvi::natives::Ped arg_player, int32_t arg_p1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA062B76B21937A68), out, arg_player, arg_p1);
}

// Source confidence: corroborated
inline shvi_status START_PLAYER_TELEPORT(
    shvi_context* context, int32_t arg_i0, shvi::natives::Vector3 arg_coords, float arg_heading,
    bool arg_b3, bool arg_b4, bool arg_p5, bool arg_p6, bool arg_p7, bool arg_p8) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xA12259A42077DD3A), arg_i0, arg_coords,
        arg_heading, arg_b3, arg_b4, arg_p5, arg_p6, arg_p7, arg_p8);
}

// Source confidence: corroborated
inline shvi_status IS_PLAYER_FREE_AIMING(
    shvi_context* context, int32_t arg_i0, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB41E31626C906982), out, arg_i0);
}

// Source confidence: corroborated
inline shvi_status STOP_PLAYER_TELEPORT(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB99FE417F7A7479E));
}

// Source confidence: corroborated
inline shvi_status SIMULATE_PLAYER_INPUT_GAIT(
    shvi_context* context, int32_t arg_i0, float arg_speed, int32_t arg_duration, float arg_heading,
    bool arg_p4, bool arg_p5) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xBDD3BCAA05F3F9C3), arg_i0, arg_speed,
        arg_duration, arg_heading, arg_p4, arg_p5);
}

// Source confidence: corroborated
inline shvi_status SET_PLAYER_TARGETING_MODE(
    shvi_context* context, int32_t arg_targetMode, bool arg_b1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xBFE18CFD29956BE0), arg_targetMode, arg_b1);
}

// Source confidence: corroborated
inline shvi_status SET_ALL_RANDOM_PEDS_FLEE_THIS_FRAME(
    shvi_context* context, shvi::natives::Ped arg_player) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD0E214F52A3E6759), arg_player);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_SECONDARY_PLAYER_PED(
    shvi_context* context, shvi::natives::Entity& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xDA47D31E9BE29968), out);
}

// Source confidence: corroborated
inline shvi_status IS_PLAYER_WANTED_LEVEL_GREATER(
    shvi_context* context, shvi::natives::Ped arg_player, int32_t arg_wantedLevel,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xDBCDB3C91E3F52B3), out, arg_player,
        arg_wantedLevel);
}

// Source confidence: corroborated
inline shvi_status IS_PLAYER_TARGETTING_ENTITY(
    shvi_context* context, int32_t arg_i0, shvi::natives::Entity arg_entity, bool arg_p2,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE9977585D8076023), out, arg_i0, arg_entity,
        arg_p2);
}

// Source confidence: corroborated
inline shvi_status IS_PLAYER_TARGETTING_ANYTHING(
    shvi_context* context, int32_t arg_i0, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF06CA07CB9FA3991), out, arg_i0);
}

// Source confidence: verified-medium
inline shvi_status GET_PLAYERS_LAST_VEHICLE(
    shvi_context* context, shvi::natives::Vehicle& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF4F4E615D069188D), out);
}

// Source confidence: verified-medium
inline shvi_status GET_PLAYER_WANTED_LEVEL(
    shvi_context* context, shvi::natives::Ped arg_player, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF6740262543ACD06), out, arg_player);
}

}  // namespace shvi::natives::PLAYER

namespace shvi::natives::POPULATION {

// Source confidence: corroborated
inline shvi_status ENABLE_AMBIENT_ROAD_POPULATION(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1ADD715E436F420B));
}

// Source confidence: corroborated
inline shvi_status GET_NUM_MODELS_IN_POPULATION_SET(
    shvi_context* context, uint32_t arg_popSetHash, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2F1B8A9B5E1CE8E1), out, arg_popSetHash);
}

// Source confidence: corroborated
inline shvi_status DISABLE_AMBIENT_ROAD_POPULATION(
    shvi_context* context, bool arg_b0, bool arg_unk) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x577DA37A39233D5C), arg_b0, arg_unk);
}

}  // namespace shvi::natives::POPULATION

namespace shvi::natives::SCRIPT {

// Source confidence: verified-descriptive
inline shvi_status VI_IS_POINT_IN_AREA(
    shvi_context* context, int32_t arg_area, shvi::natives::Vector3 arg_coords,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0EC7D28323E8FF56), out, arg_area, arg_coords);
}

// Source confidence: corroborated
inline shvi_status IS_THREAD_EXIT_REQUESTED(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x1CF8044161B109EA), out);
}

// Source confidence: corroborated
inline shvi_status SCRIPT_THREAD_ITERATOR_RESET(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x232797B2C6C7D147));
}

// Source confidence: corroborated
inline shvi_status IS_THREAD_ACTIVE(
    shvi_context* context, int32_t arg_threadId, bool arg_ignoreKilledState, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x27059BE8B91651C9), out, arg_threadId,
        arg_ignoreKilledState);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_SCRIPT_AREA_BY_NAME(
    shvi_context* context, int32_t arg_nameHash, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2C024B662D58A645), out, arg_nameHash);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_SCRIPT_ENTITY_BY_NAME(
    shvi_context* context, uint32_t arg_nameHash, shvi::natives::Entity& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x35AC71F2B30D834B), out, arg_nameHash);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_SCRIPT_PERSCHAR_BY_NAME(
    shvi_context* context, uint32_t arg_nameHash, shvi::natives::Entity& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3A50DE2EA1CAA9DD), out, arg_nameHash);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_SCRIPT_PROP_BY_NAME(
    shvi_context* context, uint32_t arg_nameHash, shvi::natives::Entity& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x50B831D1E99F53A5), out, arg_nameHash);
}

// Source confidence: corroborated
inline shvi_status SET_NO_LOADING_SCREEN(shvi_context* context, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x55FC706AA347CEA9), arg_toggle);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_SCRIPT_INDEX_BY_NAME(
    shvi_context* context, uint32_t arg_nameHash, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x56681708268EE031), out, arg_nameHash);
}

// Source confidence: corroborated
inline shvi_status DOES_SCRIPT_WITH_NAME_HASH_EXIST(
    shvi_context* context, uint32_t arg_scriptHash, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x609D7D7B5CB1768B), out, arg_scriptHash);
}

// Source confidence: corroborated
inline shvi_status SHUTDOWN_LOADING_SCREEN(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x7779252003E86281));
}

// Source confidence: corroborated
inline shvi_status SCRIPT_THREAD_ITERATOR_GET_NEXT_THREAD_ID(
    shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x817C8283C31C04E9), out);
}

// Source confidence: corroborated
inline shvi_status GET_ID_OF_THIS_THREAD(shvi_context* context, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x9410969FAAADA3CB), out);
}

// Source confidence: corroborated
inline shvi_status SET_SCRIPT_WITH_NAME_HASH_AS_NO_LONGER_NEEDED(
    shvi_context* context, uint32_t arg_scriptHash) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9837C9E1AF8DC5EA), arg_scriptHash);
}

// Source confidence: corroborated
inline shvi_status GET_HASH_OF_THIS_SCRIPT_NAME(shvi_context* context, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA3D9B69F43D36D80), out);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_SCRIPT_ARRAY_ELEMENT_BY_NAME(
    shvi_context* context, uint32_t arg_nameHash, int32_t arg_index, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA74F3E653F07CF97), out, arg_nameHash, arg_index);
}

// Source confidence: corroborated
inline shvi_status TERMINATE_THREAD(shvi_context* context, int32_t arg_threadId) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xBF15E5AD7812AD51), arg_threadId);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_SCRIPT_ARRAY_LENGTH_BY_NAME(
    shvi_context* context, uint32_t arg_nameHash, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD7871DF8F0309F1A), out, arg_nameHash);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_SCRIPT_VEHICLE_BY_NAME(
    shvi_context* context, uint32_t arg_nameHash, shvi::natives::Entity& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xEB4FCC8E8A932C82), out, arg_nameHash);
}

// Source confidence: verified-descriptive
inline shvi_status VI_GET_AREA_COORDS(
    shvi_context* context, int32_t arg_area, shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF77F6F37AB9B41BA), out, arg_area);
}

}  // namespace shvi::natives::SCRIPT

namespace shvi::natives::SHAPETEST {

// Source confidence: corroborated
// Xbox PE: signed 32-bit handle result in one VM cell.
inline shvi_status START_SHAPE_TEST_BOX(
    shvi_context* context, shvi::natives::Vector3 arg_pos, shvi::natives::Vector3 arg_dimensions,
    shvi::natives::Vector3 arg_rot, int32_t arg_rotationOrder, int32_t arg_flags,
    shvi::natives::Entity arg_entityToIgnore, int32_t arg_options,
    shvi::natives::ScrHandle& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3BBFE2E701B99E9D), out, arg_pos, arg_dimensions,
        arg_rot, arg_rotationOrder, arg_flags, arg_entityToIgnore, arg_options);
}

}  // namespace shvi::natives::SHAPETEST

namespace shvi::natives::STATS {

// Source confidence: corroborated
inline shvi_status CHAL_IS_GOAL_ACTIVE(
    shvi_context* context, uint32_t arg_chalHash, uint32_t arg_goalHash, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x68691478FB253C6D), out, arg_chalHash,
        arg_goalHash);
}

}  // namespace shvi::natives::STATS

namespace shvi::natives::STREAMING {

// Source confidence: corroborated
inline shvi_status SET_HD_AREA(
    shvi_context* context, shvi::natives::Vector3 arg_coords, float arg_radius) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x05CA34B247746FA5), arg_coords, arg_radius);
}

// Source confidence: corroborated
inline shvi_status REMOVE_CLIP_SET(shvi_context* context, int32_t arg_clipSet) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1183290F7E805E4E), arg_clipSet);
}

// Source confidence: corroborated
inline shvi_status CLEAR_FOCUS(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1B6C104179335083));
}

// Source confidence: corroborated
inline shvi_status HAS_CLIP_SET_LOADED(
    shvi_context* context, int32_t arg_clipSet, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x25E33C4DE0DC2949), out, arg_clipSet);
}

// Source confidence: corroborated
inline shvi_status REQUEST_NAMED_PTFX_ASSET(
    shvi_context* context, uint32_t arg_fxNameHash) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x43F2B1700D4DCAC4), arg_fxNameHash);
}

// Source confidence: corroborated
inline shvi_status REMOVE_NAMED_PTFX_ASSET(
    shvi_context* context, uint32_t arg_fxNameHash) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x61E37E5D0DF7997D), arg_fxNameHash);
}

// Source confidence: corroborated
inline shvi_status HAS_NAMED_PTFX_ASSET_LOADED(
    shvi_context* context, uint32_t arg_fxNameHash, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6EC70A299A448D0D), out, arg_fxNameHash);
}

// Source confidence: corroborated
inline shvi_status SET_FOCUS_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x70B42CF66AA5122A), arg_entity);
}

// Source confidence: corroborated
inline shvi_status REQUEST_CLIP_SET(shvi_context* context, int32_t arg_clipSet) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x857DFED91089EE4A), arg_clipSet);
}

// Source confidence: corroborated
inline shvi_status SET_FOCUS_POS_AND_VEL(
    shvi_context* context, shvi::natives::Vector3 arg_coords,
    shvi::natives::Vector3 arg_offset) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x99BABF1DDA091077), arg_coords, arg_offset);
}

// Source confidence: corroborated
inline shvi_status REQUEST_COLLISION_AT_COORD(
    shvi_context* context, shvi::natives::Vector3 arg_coords) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9D5FCC36F5C8DF0E), arg_coords);
}

// Source confidence: corroborated
inline shvi_status REMOVE_ANIM_DICT(shvi_context* context, int32_t arg_animDict) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xAC5CC2B9B89CEBAF), arg_animDict);
}

// Source confidence: corroborated
inline shvi_status IS_PLAYER_SWITCH_IN_PROGRESS(shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xAD6886E212DF34E0), out);
}

// Source confidence: corroborated
inline shvi_status REQUEST_ADDITIONAL_COLLISION_AT_COORD(
    shvi_context* context, shvi::natives::Vector3 arg_coords) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xAF2E76B07C5728E9), arg_coords);
}

// Source confidence: corroborated
inline shvi_status CLEAR_HD_AREA(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB1AD8D7227C4DDBC));
}

// Source confidence: corroborated
inline shvi_status REQUEST_ANIM_DICT(shvi_context* context, int32_t arg_animDict) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xCDE06B4B579D5D52), arg_animDict);
}

// Source confidence: corroborated
inline shvi_status DOES_ANIM_DICT_EXIST(
    shvi_context* context, int32_t arg_animDict, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF280EAF2AC80BB34), out, arg_animDict);
}

// Source confidence: corroborated
inline shvi_status HAS_ANIM_DICT_LOADED(
    shvi_context* context, int32_t arg_animDict, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xFF64BF35D8009017), out, arg_animDict);
}

}  // namespace shvi::natives::STREAMING

namespace shvi::natives::SYSTEM {

// Source confidence: corroborated
inline shvi_status SET_THIS_THREAD_PRIORITY(shvi_context* context, int32_t arg_priority) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0D120D5EBD49A211), arg_priority);
}

}  // namespace shvi::natives::SYSTEM

namespace shvi::natives::TASK {

// Source confidence: corroborated
inline shvi_status TASK_FORCE_MOTION_STATE(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_state,
    bool arg_forceRestart) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0010E854B0FA91E5), arg_ped, arg_state,
        arg_forceRestart);
}

// Source confidence: corroborated
inline shvi_status GET_SEQUENCE_PROGRESS(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x01E1CACCFF56FEF3), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status GET_VEHICLE_WAYPOINT_PROGRESS(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x03991EA667DB3007), out, arg_vehicle);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status GET_SCRIPTED_COVER_POINT_COORDS(
    shvi_context* context, shvi::natives::ScrHandle arg_coverpoint,
    shvi::natives::Vector3& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x03D5C17AA6B5EFD7), out, arg_coverpoint);
}

// Source confidence: corroborated
inline shvi_status IS_MOVE_BLEND_RATIO_SPRINTING(
    shvi_context* context, float arg_moveBlendRatio, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0567EB1DDB5D528B), out, arg_moveBlendRatio);
}

// Source confidence: corroborated
inline shvi_status WAYPOINT_PLAYBACK_OVERRIDE_SPEED(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_speed, bool arg_p2, float arg_p3,
    bool arg_p4) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0587717A8282D4B8), arg_ped, arg_speed, arg_p2,
        arg_p3, arg_p4);
}

// Source confidence: corroborated
inline shvi_status CLEAR_PED_SECONDARY_TASK(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x06DF28F8E8931309), arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_RUNNING_TASK_ITEM_INTERACTION(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_b1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0742F4121381B7F0), out, arg_ped, arg_b1);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_AIM_AT_COORD(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x07BB43F0BB83E161), arg_ped, arg_coords);
}

// Source confidence: corroborated
inline shvi_status TASK_CARRIABLE(
    shvi_context* context, shvi::natives::Entity arg_entity, uint32_t arg_carryConfig,
    shvi::natives::Ped arg_carrier, uint32_t arg_carriableSlot, int32_t arg_flags) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0CA3380A0F4B08A6), arg_entity, arg_carryConfig,
        arg_carrier, arg_carriableSlot, arg_flags);
}

// Source confidence: corroborated
inline shvi_status IS_PED_GETTING_UP(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0D0FF113D58B1E2A), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_MISSION_PED_TARGET(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vehicle arg_vehicle,
    shvi::natives::Ped arg_pedTarget, int32_t arg_missionType, float arg_maxSpeed,
    uint32_t arg_drivingStyle, float arg_minDistance, float arg_straightLineDistance,
    bool arg_DriveAgainstTraffic) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0EA29A856BABAD72), arg_ped, arg_vehicle,
        arg_pedTarget, arg_missionType, arg_maxSpeed, arg_drivingStyle, arg_minDistance,
        arg_straightLineDistance, arg_DriveAgainstTraffic);
}

// Source confidence: corroborated
inline shvi_status IS_PED_STILL(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x1070FE7F53D6DAC1), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_MISSION(
    shvi_context* context, shvi::natives::Ped arg_driver, shvi::natives::Vehicle arg_vehicle,
    shvi::natives::Vehicle arg_vehicleTarget, int32_t arg_missionType, float arg_cruiseSpeed,
    uint32_t arg_drivingStyle, float arg_targetReached, float arg_straightLineDistance,
    bool arg_DriveAgainstTraffic) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x10C943219A6BD81F), arg_driver, arg_vehicle,
        arg_vehicleTarget, arg_missionType, arg_cruiseSpeed, arg_drivingStyle, arg_targetReached,
        arg_straightLineDistance, arg_DriveAgainstTraffic);
}

// Source confidence: corroborated
inline shvi_status TASK_STAND_STILL(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_time) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x126CE6A66E641EC1), arg_ped, arg_time);
}

// Source confidence: corroborated
inline shvi_status WAYPOINT_PLAYBACK_STOP_AIMING_OR_SHOOTING(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x14471D15B8105FBF), arg_ped);
}

// Source confidence: corroborated
inline shvi_status TASK_GO_TO_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity, shvi::natives::Entity arg_target,
    int32_t arg_duration, float arg_moveBlendRatio, float arg_slowDownDistance) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x14F2E77D95F8EDBA), arg_entity, arg_target,
        arg_duration, arg_moveBlendRatio, arg_slowDownDistance);
}

// Source confidence: corroborated
inline shvi_status IS_WAYPOINT_PLAYBACK_GOING_ON_FOR_VEHICLE(
    shvi_context* context, shvi::natives::Entity arg_p0, int32_t arg_p1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x15D679730AECB6BC), out, arg_p0, arg_p1);
}

// Source confidence: corroborated
inline shvi_status GET_ACTIVE_VEHICLE_MISSION_TYPE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x1A12B354ACB51459), out, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status TASK_SKY_DIVE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_instant) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1AC94F5F9FE8C930), arg_ped, arg_instant);
}

// Source confidence: corroborated
inline shvi_status VEHICLE_WAYPOINT_PLAYBACK_OVERRIDE_SPEED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, float arg_speed) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1F5BCE28EDE0FA6C), arg_vehicle, arg_speed);
}

// Source confidence: corroborated
inline shvi_status TASK_GO_STRAIGHT_TO_COORD_RELATIVE_TO_ENTITY(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity arg_entity,
    shvi::natives::Vector3 arg_coords, float arg_moveBlendRatio, int32_t arg_i4,
    int32_t arg_time) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1FBF2ED19E1C9F48), arg_ped, arg_entity,
        arg_coords, arg_moveBlendRatio, arg_i4, arg_time);
}

// Source confidence: corroborated
inline shvi_status TASK_TURN_TO_FACE_CLOSEST_PED(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_p1, float arg_p2,
    int32_t arg_p3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x2422C90D7BE86BE6), arg_ped, arg_p1, arg_p2,
        arg_p3);
}

// Source confidence: corroborated
inline shvi_status TASK_PERFORM_SEQUENCE(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_taskSequenceId) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x26F275C4A545C679), arg_ped, arg_taskSequenceId);
}

// Source confidence: corroborated
inline shvi_status TASK_SHOCKING_EVENT_REACT(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_p1, bool arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x27C7F9A4BADBE634), arg_ped, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status WAYPOINT_PLAYBACK_GET_IS_PAUSED(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2BC0FE348FEC8A58), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status STOP_ANIM_TASK(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_animDictionary,
    int32_t arg_animationName, float arg_blendDelta) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x2BF15FF56800C95E), arg_entity, arg_animDictionary,
        arg_animationName, arg_blendDelta);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_SHOOT_AT_COORD(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    float arg_fireTolerance) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x2C636492AE6F8691), arg_ped, arg_coords,
        arg_fireTolerance);
}

// Source confidence: corroborated
inline shvi_status VEHICLE_WAYPOINT_PLAYBACK_USE_DEFAULT_SPEED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x2D7B769CA314DA58), arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status STOP_ANIM_PLAYBACK(
    shvi_context* context, shvi::natives::Entity arg_entity, int32_t arg_priority,
    bool arg_secondary) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x2DC73A2E11F7366D), arg_entity, arg_priority,
        arg_secondary);
}

// Source confidence: corroborated
inline shvi_status TASK_GO_TO_COORD_ANY_MEANS_EXTRA_PARAMS(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    float arg_moveBlendRatio, shvi::natives::Vehicle arg_vehicle,
    bool arg_useLongRangeVehiclePathing, uint32_t arg_drivingFlags,
    float arg_maxRangeToShootTargets, float arg_extraVehToTargetDistToPreferVehicle,
    float arg_driveStraightLineDistance, int32_t arg_extraFlags, float arg_warpTimerMS) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x3024E436E22BA061), arg_ped, arg_coords,
        arg_moveBlendRatio, arg_vehicle, arg_useLongRangeVehiclePathing, arg_drivingFlags,
        arg_maxRangeToShootTargets, arg_extraVehToTargetDistToPreferVehicle,
        arg_driveStraightLineDistance, arg_extraFlags, arg_warpTimerMS);
}

// Source confidence: corroborated
inline shvi_status WAYPOINT_PLAYBACK_START_SHOOTING_AT_COORD(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    bool arg_p4, uint32_t arg_firingPattern, float arg_f4) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x3362498EFA85DA30), arg_ped, arg_coords, arg_p4,
        arg_firingPattern, arg_f4);
}

// Source confidence: corroborated
inline shvi_status GET_PED_DESIRED_MOVE_BLEND_RATIO(
    shvi_context* context, shvi::natives::Ped arg_ped, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x357AEC127AE82B59), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status PED_HAS_USE_SCENARIO_TASK(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x37863328D6A1C331), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status GET_IS_TASK_ACTIVE(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_taskType, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3855BEAA4F89FCCE), out, arg_ped, arg_taskType);
}

// Source confidence: corroborated
inline shvi_status GET_ITEM_INTERACTION_STATE(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x390A1492955C235D), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status TASK_GUARD_ASSIGNED_DEFENSIVE_AREA(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    float arg_heading, float arg_maxPatrolProximity, int32_t arg_timer) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x420677642D5DF811), arg_ped, arg_coords,
        arg_heading, arg_maxPatrolProximity, arg_timer);
}

// Source confidence: corroborated
inline shvi_status TASK_SHUFFLE_TO_NEXT_VEHICLE_SEAT(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vehicle arg_vehicle,
    int32_t arg_useAlternateShuffle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4259BC148557FDF6), arg_ped, arg_vehicle,
        arg_useAlternateShuffle);
}

// Source confidence: corroborated
inline shvi_status TASK_PERSISTENT_CHARACTER(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x42763C27BC6E8FF3), arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_CUFFED(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x436EF97A8B1AA64C), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status WAYPOINT_RECORDING_GET_SPEED_AT_POINT(
    shvi_context* context, int32_t arg_name, int32_t arg_point, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x43CC5356FFA9DD51), out, arg_name, arg_point);
}

// Source confidence: corroborated
inline shvi_status GET_ITEM_INTERACTION_ITEM_ID(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_b1, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x442FF77C7FBBDA3B), out, arg_ped, arg_b1);
}

// Source confidence: corroborated
inline shvi_status SET_DRIVE_TASK_MAX_CRUISE_SPEED(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_maxCruiseSpeed) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x460F48B9BFB5A556), arg_ped, arg_maxCruiseSpeed);
}

// Source confidence: corroborated
inline shvi_status ASSISTED_MOVEMENT_SET_ROUTE_PROPERTIES(
    shvi_context* context, int32_t arg_route, int32_t arg_props) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x48E9D1E42AFFD287), arg_route, arg_props);
}

// Source confidence: corroborated
inline shvi_status TASK_EVERYONE_LEAVE_VEHICLE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_b1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4B46DD8D806C96E5), arg_vehicle, arg_b1);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_TEMP_ACTION(
    shvi_context* context, shvi::natives::Ped arg_driver, shvi::natives::Vehicle arg_vehicle,
    int32_t arg_action, int32_t arg_time) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4CC61ED63BD62311), arg_driver, arg_vehicle,
        arg_action, arg_time);
}

// Source confidence: corroborated
inline shvi_status REQUEST_WAYPOINT_RECORDING(shvi_context* context, int32_t arg_name) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4D84A86D611049D1), arg_name);
}

// Source confidence: corroborated
inline shvi_status TASK_CLEAR_LOOK_AT(shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4E646976F07FB0E2), arg_ped);
}

// Source confidence: corroborated
inline shvi_status WAYPOINT_PLAYBACK_USE_DEFAULT_SPEED(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4ED2F7FF9A6627CB), arg_ped);
}

// Source confidence: corroborated
inline shvi_status TASK_PAUSE(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_ms) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4F356FBD18C5D992), arg_ped, arg_ms);
}

// Source confidence: corroborated
inline shvi_status SET_TASK_VEHICLE_CHASE_IDEAL_PURSUIT_DISTANCE(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_distance) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5341B1229C649BD0), arg_ped, arg_distance);
}

// Source confidence: corroborated
inline shvi_status WAYPOINT_PLAYBACK_PAUSE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1, bool arg_p2,
    bool arg_p3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x55F9012AF0CBDAB9), arg_ped, arg_p1, arg_p2,
        arg_p3);
}

// Source confidence: corroborated
inline shvi_status TASK_OPEN_VEHICLE_DOOR(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vehicle arg_vehicle,
    int32_t arg_timeOut, int32_t arg_seat, float arg_speed) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5B775F9D69A86E56), arg_ped, arg_vehicle,
        arg_timeOut, arg_seat, arg_speed);
}

// Source confidence: corroborated
inline shvi_status SET_SEQUENCE_TO_REPEAT(
    shvi_context* context, int32_t arg_taskSequenceId, int32_t arg_repeatMode) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5BE1B518A738F30C), arg_taskSequenceId,
        arg_repeatMode);
}

// Source confidence: corroborated
inline shvi_status TASK_WANDER_IN_AREA(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    float arg_radius, float arg_p5, float arg_p6, bool arg_p7) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5C5F0CEA1FABCB93), arg_ped, arg_coords,
        arg_radius, arg_p5, arg_p6, arg_p7);
}

// Source confidence: corroborated
inline shvi_status REMOVE_WAYPOINT_RECORDING(shvi_context* context, int32_t arg_name) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5E3DA23700E474B5), arg_name);
}

// Source confidence: corroborated
inline shvi_status GET_IS_WAYPOINT_RECORDING_LOADED(
    shvi_context* context, int32_t arg_name, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x5FF9C3A234B17417), out, arg_name);
}

// Source confidence: corroborated
inline shvi_status CLOSE_SEQUENCE_TASK(shvi_context* context, int32_t arg_taskSequenceId) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x619C9F34C618D436), arg_taskSequenceId);
}

// Source confidence: corroborated
inline shvi_status TASK_FLY_TO_COORD(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_travelMbr,
    shvi::natives::Vector3 arg_coords, bool arg_p5, bool arg_p6) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x6258DFBD29303D2A), arg_ped, arg_travelMbr,
        arg_coords, arg_p5, arg_p6);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_DRIVE_WANDER(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vehicle arg_vehicle,
    float arg_speed, uint32_t arg_drivingStyle, bool arg_b4) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x62CC82FFB7FEBD6A), arg_ped, arg_vehicle,
        arg_speed, arg_drivingStyle, arg_b4);
}

// Source confidence: corroborated
inline shvi_status TASK_SET_BLOCKING_OF_NON_TEMPORARY_EVENTS(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x677CE2966F2DEA9E), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status TASK_ACHIEVE_HEADING(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_heading,
    int32_t arg_timeout) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x6780E0C26C46C5C8), arg_ped, arg_heading,
        arg_timeout);
}

// Source confidence: corroborated
inline shvi_status TASK_DUCK(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x679453DC5EB4A040), arg_ped, arg_p1);
}

// Source confidence: corroborated
inline shvi_status TASK_PARACHUTE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_giveParachuteItem,
    bool arg_instant) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x68117E542D0E3AC3), arg_ped, arg_giveParachuteItem,
        arg_instant);
}

// Source confidence: corroborated
inline shvi_status CUFF_PED(shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x69182E8B867EFC85), arg_ped);
}

// Source confidence: corroborated
inline shvi_status TASK_REACT(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity arg_reactingTo,
    shvi::natives::Vector3 arg_coords, uint32_t arg_reactionNameHash, float arg_p6, float arg_p7,
    int32_t arg_p8) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x6DF1E48F3B3CD3CE), arg_ped, arg_reactingTo,
        arg_coords, arg_reactionNameHash, arg_p6, arg_p7, arg_p8);
}

// Source confidence: corroborated
inline shvi_status UNCUFF_PED(shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x707803B098BF90D3), arg_ped);
}

// Source confidence: corroborated
inline shvi_status TASK_COWER(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_duration,
    shvi::natives::Ped arg_pedToCowerFrom, int32_t arg_p3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x716F71EAC14E0161), arg_ped, arg_duration,
        arg_pedToCowerFrom, arg_p3);
}

// Source confidence: corroborated
inline shvi_status TASK_WANDER_SWIM(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x74380FC4AD815C24), arg_ped, arg_p1);
}

// Source confidence: corroborated
inline shvi_status GET_VEHICLE_WAYPOINT_TARGET_POINT(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x7461A442BE949D53), out, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status TASK_SET_SPHERE_DEFENSIVE_AREA(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    float arg_radius) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x74AD565B6CC3F9AE), arg_ped, arg_coords,
        arg_radius);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_SHOOT_AT_PED(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped arg_target,
    float arg_fireTolerance) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x778DEB27EF54EF84), arg_ped, arg_target,
        arg_fireTolerance);
}

// Source confidence: corroborated
inline shvi_status GET_WAYPOINT_DISTANCE_ALONG_ROUTE(
    shvi_context* context, int32_t arg_name, int32_t arg_point, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x789C1B685A4896FA), out, arg_name, arg_point);
}

// Source confidence: corroborated
inline shvi_status GET_SCRIPT_TASK_STATUS(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_taskHash, bool arg_p2,
    int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x79CD772A880E4147), out, arg_ped, arg_taskHash,
        arg_p2);
}

// Source confidence: corroborated
inline shvi_status IS_PED_ACTIVE_IN_SCENARIO(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_scenario, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x7D37D33C55ECA06B), out, arg_ped, arg_scenario);
}

// Source confidence: corroborated
inline shvi_status TASK_USE_NEAREST_SCENARIO_CHAIN_TO_COORD(
    shvi_context* context, shvi::natives::Entity arg_entity0, shvi::natives::Ped arg_ped,
    float arg_distance, int32_t arg_p5, bool arg_p6, bool arg_p7, bool arg_p8) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x818FD74C6025E4C2), arg_entity0, arg_ped,
        arg_distance, arg_p5, arg_p6, arg_p7, arg_p8);
}

// Source confidence: corroborated
inline shvi_status SET_DRIVE_TASK_DRIVING_STYLE(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_drivingStyle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x827750982531E41C), arg_ped, arg_drivingStyle);
}

// Source confidence: corroborated
inline shvi_status SET_DRIVE_TASK_CRUISE_SPEED(
    shvi_context* context, shvi::natives::Ped arg_driver, float arg_cruiseSpeed) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x82CE26F7A3647B42), arg_driver, arg_cruiseSpeed);
}

// Source confidence: corroborated
inline shvi_status CLEAR_PED_TASKS_IMMEDIATELY(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1, bool arg_resetCrouch) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x834CDF67555CB075), arg_ped, arg_p1,
        arg_resetCrouch);
}

// Source confidence: corroborated
inline shvi_status WAYPOINT_PLAYBACK_START_AIMING_AT_PED(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped arg_target, bool arg_p2,
    float arg_f3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x83C662D6DF1CCF6C), arg_ped, arg_target, arg_p2,
        arg_f3);
}

// Source confidence: corroborated
inline shvi_status TASK_COMBAT_ANIMAL_WARN(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped arg_p1,
    int32_t arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x8499F169069F0C2A), arg_ped, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status TASK_HANDS_UP(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_duration,
    shvi::natives::Ped arg_facingPed, int32_t arg_timeToFacePed, int32_t arg_flags) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x865806EF0D154CE6), arg_ped, arg_duration,
        arg_facingPed, arg_timeToFacePed, arg_flags);
}

// Source confidence: corroborated
inline shvi_status TASK_GO_TO_COORD_ANY_MEANS(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    float arg_speed, shvi::natives::Entity arg_entity, bool arg_p6, uint32_t arg_walkingStyle,
    float arg_p8) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x8705C177A43BB734), arg_ped, arg_coords, arg_speed,
        arg_entity, arg_p6, arg_walkingStyle, arg_p8);
}

// Source confidence: corroborated
inline shvi_status UPDATE_TASK_HANDS_UP_DURATION(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_duration) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x876C37CB56703502), arg_ped, arg_duration);
}

// Source confidence: corroborated
inline shvi_status VEHICLE_WAYPOINT_PLAYBACK_RESUME(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x87C62B6D23FB0355), arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_MISSION_COORS_TARGET(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vehicle arg_vehicle,
    shvi::natives::Vector3 arg_coords, int32_t arg_mission, float arg_cruiseSpeed,
    uint32_t arg_drivingStyle, float arg_targetReached, float arg_straightLineDistance,
    bool arg_DriveAgainstTraffic) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x88CE073C0F50DF55), arg_ped, arg_vehicle,
        arg_coords, arg_mission, arg_cruiseSpeed, arg_drivingStyle, arg_targetReached,
        arg_straightLineDistance, arg_DriveAgainstTraffic);
}

// Source confidence: corroborated
inline shvi_status VEHICLE_WAYPOINT_PLAYBACK_PAUSE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x8C99943A75B1953C), arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status TASK_PERFORM_SEQUENCE_FROM_PROGRESS(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_taskIndex, int32_t arg_progress1,
    int32_t arg_progress2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x8CFDCB0F76DDE4E9), arg_ped, arg_taskIndex,
        arg_progress1, arg_progress2);
}

// Source confidence: corroborated
inline shvi_status TASK_GUARD_CURRENT_POSITION(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_maxPatrolProximity,
    float arg_defensiveAreaRadius, bool arg_setDefensiveArea) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x8D1C034BB5A75B85), arg_ped,
        arg_maxPatrolProximity, arg_defensiveAreaRadius, arg_setDefensiveArea);
}

// Source confidence: corroborated
inline shvi_status SET_PED_DESIRED_MOVE_BLEND_RATIO(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_newMoveBlendRatio) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x8E96ED3AE167D537), arg_ped,
        arg_newMoveBlendRatio);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 9.
inline shvi_status TASK_PUT_PED_DIRECTLY_INTO_COVER(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    int32_t arg_timeout, bool arg_p5, float arg_p6, bool arg_p7, bool arg_p8,
    shvi::natives::ScrHandle arg_coverpoint, bool arg_p10, bool arg_p11, bool arg_p12) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x941E0131BE8DC6C1), arg_ped, arg_coords,
        arg_timeout, arg_p5, arg_p6, arg_p7, arg_p8, arg_coverpoint, arg_p10, arg_p11, arg_p12);
}

// Source confidence: corroborated
inline shvi_status USE_WAYPOINT_RECORDING_AS_ASSISTED_MOVEMENT_ROUTE(
    shvi_context* context, int32_t arg_waypointRecording, bool arg_p1, float arg_p2, float arg_p3,
    bool arg_b4, bool arg_b5, bool arg_p4) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x94EF6A4AA5CAC471), arg_waypointRecording, arg_p1,
        arg_p2, arg_p3, arg_b4, arg_b5, arg_p4);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_PARK(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vehicle arg_vehicle,
    shvi::natives::Vector3 arg_coords, float arg_heading, int32_t arg_mode, float arg_radius,
    bool arg_keepEngineOn) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9715C8B1F0C1CB16), arg_ped, arg_vehicle,
        arg_coords, arg_heading, arg_mode, arg_radius, arg_keepEngineOn);
}

// Source confidence: corroborated
inline shvi_status TASK_SEEK_CLEAR_LOS_TO_ENTITY(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity arg_entity,
    float arg_p2, float arg_p3, float arg_p4) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9773DF5B7280D59C), arg_ped, arg_entity, arg_p2,
        arg_p3, arg_p4);
}

// Source confidence: corroborated
inline shvi_status TASK_USE_NEAREST_SCENARIO_TO_COORD(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    float arg_distance, int32_t arg_duration, bool arg_p6, bool arg_p7, bool arg_p8,
    bool arg_p9) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9991D4F1CDD40215), arg_ped, arg_coords,
        arg_distance, arg_duration, arg_p6, arg_p7, arg_p8, arg_p9);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_DRIVE_TO_COORD(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vehicle arg_vehicle,
    shvi::natives::Vector3 arg_coords, float arg_speed, int32_t arg_drivingStyle,
    uint32_t arg_vehicleModel, int32_t arg_drivingMode, float arg_stopRange,
    float arg_straightLineDist) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9A6288581D5D55D0), arg_ped, arg_vehicle,
        arg_coords, arg_speed, arg_drivingStyle, arg_vehicleModel, arg_drivingMode, arg_stopRange,
        arg_straightLineDist);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_ESCORT(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vehicle arg_vehicle,
    shvi::natives::Vehicle arg_targetVehicle, int32_t arg_drivingStyle, float arg_minDistance,
    uint32_t arg_minHeightAboveTerrain, float arg_noRoadsDistance) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xA0CFDBFFF0591B48), arg_ped, arg_vehicle,
        arg_targetVehicle, arg_drivingStyle, arg_minDistance, arg_minHeightAboveTerrain,
        arg_noRoadsDistance);
}

// Source confidence: corroborated
inline shvi_status TASK_FLY_AWAY(
    shvi_context* context, shvi::natives::Ped arg_ped,
    shvi::natives::Ped arg_fleeFromTarget) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xA5C3D6831795AC84), arg_ped, arg_fleeFromTarget);
}

// Source confidence: corroborated
inline shvi_status TASK_RELOAD_WEAPON(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_drawWeapon) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xA94632D29D2D6E90), arg_ped, arg_drawWeapon);
}

// Source confidence: corroborated
inline shvi_status GET_PED_WAYPOINT_PROGRESS(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xAFFE1F6BD8DF5558), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status WAYPOINT_PLAYBACK_RESUME(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1, int32_t arg_p2,
    int32_t arg_p3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB3AB82D2DBB08F37), arg_ped, arg_p1, arg_p2,
        arg_p3);
}

// Source confidence: corroborated
inline shvi_status TASK_USE_SCENARIO_POINT(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity arg_entity1,
    int32_t arg_conditionalAnim, int32_t arg_p3, bool arg_p4, bool arg_p5, uint32_t arg_p6,
    bool arg_p7, float arg_p8, bool arg_b9, bool arg_p9) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB4957DE3332519CD), arg_ped, arg_entity1,
        arg_conditionalAnim, arg_p3, arg_p4, arg_p5, arg_p6, arg_p7, arg_p8, arg_b9, arg_p9);
}

// Source confidence: corroborated
inline shvi_status TASK_ENTER_VEHICLE(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vehicle arg_vehicle,
    int32_t arg_timeout, int32_t arg_seat, float arg_speed, int32_t arg_flag) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB92F63573DF1AF55), arg_ped, arg_vehicle,
        arg_timeout, arg_seat, arg_speed, arg_flag);
}

// Source confidence: corroborated
inline shvi_status GET_IS_CARRIABLE_ENTITY(
    shvi_context* context, shvi::natives::Entity arg_entity, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xBC363069F33018D4), out, arg_entity);
}

// Source confidence: corroborated
inline shvi_status TASK_CLIMB(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_usePlayerLaunchForce) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xBCAEED0E7626033D), arg_ped,
        arg_usePlayerLaunchForce);
}

// Source confidence: corroborated
inline shvi_status TASK_LEAVE_ANY_VEHICLE(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_delayTime,
    int32_t arg_flags) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC090DDB8AFB2AB20), arg_ped, arg_delayTime,
        arg_flags);
}

// Source confidence: corroborated
inline shvi_status TASK_USE_NEAREST_SCENARIO_TO_COORD_WARP(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    float arg_distance, int32_t arg_duration, bool arg_p6, bool arg_p7, bool arg_p8,
    bool arg_p9) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC094893CA71D1F0D), arg_ped, arg_coords,
        arg_distance, arg_duration, arg_p6, arg_p7, arg_p8, arg_p9);
}

// Source confidence: corroborated
inline shvi_status IS_WAYPOINT_PLAYBACK_GOING_ON_FOR_PED(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_waypointRecording,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xC23A649B1FC4C0D2), out, arg_ped,
        arg_waypointRecording);
}

// Source confidence: corroborated
// Xbox PE: 32-bit handle input at VM cell(s) 0.
inline shvi_status REMOVE_COVER_POINT(
    shvi_context* context, shvi::natives::ScrHandle arg_coverpoint) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC276E8EA51D7836D), arg_coverpoint);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_GOTO_NAVMESH(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vehicle arg_vehicle,
    shvi::natives::Vector3 arg_coords, float arg_speed, uint32_t arg_behaviorFlag,
    float arg_stoppingRange) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC3101D11E6A5114E), arg_ped, arg_vehicle,
        arg_coords, arg_speed, arg_behaviorFlag, arg_stoppingRange);
}

// Source confidence: corroborated
inline shvi_status TASK_HELI_CHASE(
    shvi_context* context, shvi::natives::Ped arg_pilot, shvi::natives::Entity arg_entityToFollow,
    shvi::natives::Vector3 arg_coords) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC72F525F537C4E24), arg_pilot, arg_entityToFollow,
        arg_coords);
}

// Source confidence: corroborated
inline shvi_status GET_NAVMESH_ROUTE_RESULT(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xC7D5F0579CD17CE0), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status TASK_BARK(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped arg_barkAtTarget,
    bool arg_b2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC94D0C0D7C403E07), arg_ped, arg_barkAtTarget,
        arg_b2);
}

// Source confidence: corroborated
inline shvi_status SET_TASK_VEHICLE_CHASE_BEHAVIOR_FLAG(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_flag, bool arg_set) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC9F2CE183399A553), arg_ped, arg_flag, arg_set);
}

// Source confidence: corroborated
inline shvi_status TASK_FOLLOW_TO_OFFSET_OF_ENTITY(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity arg_entity,
    shvi::natives::Vector3 arg_offset, float arg_movementSpeed, int32_t arg_timeout,
    float arg_stoppingRange, bool arg_p9, bool arg_walkOnly, bool arg_p11, bool arg_p12,
    bool arg_p13) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xCA847381CFB51BD1), arg_ped, arg_entity,
        arg_offset, arg_movementSpeed, arg_timeout, arg_stoppingRange, arg_p9, arg_walkOnly,
        arg_p11, arg_p12, arg_p13);
}

// Source confidence: corroborated
inline shvi_status TASK_START_SCENARIO_AT_POSITION(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_scenarioHash,
    shvi::natives::Vector3 arg_coords, float arg_heading, int32_t arg_duration,
    bool arg_sittingScenario, bool arg_teleport, int32_t arg_p9, float arg_p10,
    bool arg_p11) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xCB50C32EB2E09E03), arg_ped, arg_scenarioHash,
        arg_coords, arg_heading, arg_duration, arg_sittingScenario, arg_teleport, arg_p9, arg_p10,
        arg_p11);
}

// Source confidence: corroborated
inline shvi_status TASK_CLEAR_DEFENSIVE_AREA(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xCE2E6E826A593B95), arg_ped);
}

// Source confidence: corroborated
inline shvi_status TASK_ANIMAL_ALERTED(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped arg_p1,
    int32_t arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD0373A9A68626CC8), arg_ped, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status IS_PED_STRAFING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD21B81F61BA480DD), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_MOUNTED_WEAPON_TARGET(
    shvi_context* context, shvi::natives::Ped arg_shootingPed, shvi::natives::Ped arg_targetPed,
    shvi::natives::Vehicle arg_targetVehicle, shvi::natives::Vector3 arg_coords) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD392D44633276DE6), arg_shootingPed, arg_targetPed,
        arg_targetVehicle, arg_coords);
}

// Source confidence: corroborated
inline shvi_status IS_PED_SPRINTING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD3F03E97A81BA832), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_PED_WALKING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD464F8E521B3E7B4), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_AIM_AT_PED(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped arg_target) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD4F74F681BE77AA6), arg_ped, arg_target);
}

// Source confidence: corroborated
inline shvi_status MAKE_OBJECT_NOT_CARRIABLE(
    shvi_context* context, shvi::natives::Object arg_object) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD6F67CB29840312D), arg_object);
}

// Source confidence: corroborated
inline shvi_status TASK_CLIMB_LADDER(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_p1, bool arg_b2, bool arg_p2,
    float arg_f4, bool arg_p3, shvi::natives::Vector3 arg_vec6) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD7A5C7EB49367806), arg_ped, arg_p1, arg_b2,
        arg_p2, arg_f4, arg_p3, arg_vec6);
}

// Source confidence: corroborated
inline shvi_status TASK_DRIVE_BY(
    shvi_context* context, shvi::natives::Ped arg_driverPed, shvi::natives::Ped arg_targetPed,
    shvi::natives::Vehicle arg_targetVehicle, shvi::natives::Vector3 arg_target,
    float arg_distanceToShoot, int32_t arg_pedAccuracy, bool arg_pushUnderneathDrivingTaskIfDriving,
    uint32_t arg_firingPattern) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD88C5E8ED0750F17), arg_driverPed, arg_targetPed,
        arg_targetVehicle, arg_target, arg_distanceToShoot, arg_pedAccuracy,
        arg_pushUnderneathDrivingTaskIfDriving, arg_firingPattern);
}

// Source confidence: corroborated
inline shvi_status TASK_WANDER_STANDARD(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_heading,
    int32_t arg_flags) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD8B095E444631F88), arg_ped, arg_heading,
        arg_flags);
}

// Source confidence: corroborated
inline shvi_status IS_PED_IN_WRITHE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD91829BF21492ADE), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status TASK_WALK_AWAY(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity arg_entity) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE197A706FB530538), arg_ped, arg_entity);
}

// Source confidence: corroborated
inline shvi_status WAYPOINT_PLAYBACK_START_SHOOTING_AT_ENTITY(
    shvi_context* context, shvi::natives::Ped arg_p0, shvi::natives::Entity arg_p1, bool arg_p2,
    uint32_t arg_p3, float arg_p4) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE3EE692DB50BA708), arg_p0, arg_p1, arg_p2, arg_p3,
        arg_p4);
}

// Source confidence: corroborated
inline shvi_status VEHICLE_WAYPOINT_PLAYBACK_GET_IS_PAUSED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE74F4F76B292CF54), out, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status TASK_ARREST_PED(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped arg_target) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE87A8D4E0C465875), arg_ped, arg_target);
}

// Source confidence: corroborated
inline shvi_status IS_PED_RUNNING(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xE890D75D3AD79003), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status CLEAR_PED_TASKS(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1, bool arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE9500D321E10C3ED), arg_ped, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_DRIVE_TO_DESTINATION(
    shvi_context* context, shvi::natives::Ped arg_driver, shvi::natives::Vehicle arg_vehicle,
    shvi::natives::Vector3 arg_coords, float arg_speed, uint32_t arg_drivingFlags, int32_t arg_p7,
    float arg_stoppingRange1, float arg_stoppingRange2, bool arg_b8, bool arg_p10) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xEBCABA7C80DBE5F2), arg_driver, arg_vehicle,
        arg_coords, arg_speed, arg_drivingFlags, arg_p7, arg_stoppingRange1, arg_stoppingRange2,
        arg_b8, arg_p10);
}

// Source confidence: corroborated
inline shvi_status TASK_RAPPEL_FROM_HELI(
    shvi_context* context, shvi::natives::Ped arg_ped, float arg_minHeightAboveGround) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xED06E9B6F696C4FC), arg_ped,
        arg_minHeightAboveGround);
}

// Source confidence: corroborated
inline shvi_status TASK_BOAT_MISSION(
    shvi_context* context, shvi::natives::Ped arg_pedDriver, shvi::natives::Vehicle arg_vehicle,
    shvi::natives::Vehicle arg_targetVehicle, shvi::natives::Ped arg_targetPed,
    shvi::natives::Vector3 arg_coords, int32_t arg_mission, float arg_maxSpeed,
    uint32_t arg_drivingStyle, float arg_targetReached, int32_t arg_boatFlags) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xED8319C0EA379FEC), arg_pedDriver, arg_vehicle,
        arg_targetVehicle, arg_targetPed, arg_coords, arg_mission, arg_maxSpeed, arg_drivingStyle,
        arg_targetReached, arg_boatFlags);
}

// Source confidence: corroborated
inline shvi_status TASK_START_SCENARIO_IN_PLACE_HASH(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_scenarioHash,
    int32_t arg_duration, bool arg_playEnterAnim, uint32_t arg_conditionalHash, float arg_heading,
    bool arg_p6) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xEDD6EAB0ADB4ABC9), arg_ped, arg_scenarioHash,
        arg_duration, arg_playEnterAnim, arg_conditionalHash, arg_heading, arg_p6);
}

// Source confidence: corroborated
inline shvi_status TASK_WARP_PED_INTO_VEHICLE(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vehicle arg_vehicle,
    int32_t arg_seat) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xEE3A097B6582F6EB), arg_ped, arg_vehicle,
        arg_seat);
}

// Source confidence: corroborated
inline shvi_status TASK_TURN_PED_TO_FACE_ENTITY(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Entity arg_targetEntity,
    int32_t arg_duration, float arg_p3, float arg_p4, float arg_p5) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xEEACAC53A52DC2BF), arg_ped, arg_targetEntity,
        arg_duration, arg_p3, arg_p4, arg_p5);
}

// Source confidence: corroborated
inline shvi_status WAYPOINT_PLAYBACK_START_SHOOTING_AT_PED(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped arg_ped2, bool arg_p2,
    uint32_t arg_hash3, float arg_f4) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF07C6F2318F45846), arg_ped, arg_ped2, arg_p2,
        arg_hash3, arg_f4);
}

// Source confidence: corroborated
inline shvi_status TASK_TURN_PED_TO_FACE_COORD(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vector3 arg_coords,
    int32_t arg_duration) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF53C7A8EE2256CF5), arg_ped, arg_coords,
        arg_duration);
}

// Source confidence: corroborated
inline shvi_status TASK_KNOCKED_OUT(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_i1,
    bool arg_permanently) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF5B6A5D706FBD80F), arg_ped, arg_i1,
        arg_permanently);
}

// Source confidence: corroborated
inline shvi_status TASK_WANDER_AND_CONVERSE_WITH_PED(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped arg_p1, bool arg_p2,
    bool arg_p3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF78CE8CD753892EB), arg_ped, arg_p1, arg_p2,
        arg_p3);
}

// Source confidence: corroborated
inline shvi_status TASK_COMBAT_PED(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Ped arg_targetPed,
    uint32_t arg_hash2, int32_t arg_i3, int32_t arg_combatFlags,
    int32_t arg_threatResponseFlags) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF8453B7B0E991B7B), arg_ped, arg_targetPed,
        arg_hash2, arg_i3, arg_combatFlags, arg_threatResponseFlags);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_FOLLOW(
    shvi_context* context, shvi::natives::Ped arg_driver, shvi::natives::Vehicle arg_vehicle,
    shvi::natives::Entity arg_targetEntity, float arg_speed, uint32_t arg_drivingStyle,
    int32_t arg_minDistance, bool arg_b6) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF9D91C4903ABA560), arg_driver, arg_vehicle,
        arg_targetEntity, arg_speed, arg_drivingStyle, arg_minDistance, arg_b6);
}

// Source confidence: corroborated
inline shvi_status TASK_JUMP(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_unused) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xFB1F984EF51BF79E), arg_ped, arg_unused);
}

// Source confidence: corroborated
inline shvi_status TASK_VEHICLE_CHASE(
    shvi_context* context, shvi::natives::Ped arg_driver, shvi::natives::Entity arg_targetEnt,
    int32_t arg_i2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xFC9C4CACC3F7571C), arg_driver, arg_targetEnt,
        arg_i2);
}

// Source confidence: corroborated
inline shvi_status IS_MOVE_BLEND_RATIO_RUNNING(
    shvi_context* context, float arg_moveBlendRatio, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xFE6656C62B279C93), out, arg_moveBlendRatio);
}

// Source confidence: corroborated
inline shvi_status IS_PED_EXITING_SCENARIO(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xFF376882F3C34D19), out, arg_ped, arg_p1);
}

}  // namespace shvi::natives::TASK

namespace shvi::natives::UNLOCK {

// Source confidence: corroborated
inline shvi_status UNLOCK_IS_UNLOCKED(
    shvi_context* context, uint32_t arg_unlockHash, int32_t arg_i1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x49FBF18A3B499F38), out, arg_unlockHash, arg_i1);
}

// Source confidence: corroborated
inline shvi_status UNLOCK_IS_VISIBLE(
    shvi_context* context, uint32_t arg_unlockHash, int32_t arg_i1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x8A50F6947A775EB4), out, arg_unlockHash, arg_i1);
}

}  // namespace shvi::natives::UNLOCK

namespace shvi::natives::VEHICLE {

// Source confidence: corroborated
inline shvi_status GET_LAST_PED_IN_VEHICLE_SEAT(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t arg_seatIndex,
    shvi::natives::Ped& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x011502588BA7C4E6), out, arg_vehicle,
        arg_seatIndex);
}

// Source confidence: corroborated
inline shvi_status STOP_BRINGING_VEHICLE_TO_HALT(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0225E7D183F9CCF4), arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_INFLUENCES_WANTED_LEVEL(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x02AFE25D3E7BD0BF), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME(
    shvi_context* context, float arg_multiplier) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x03D84ECC9F9C8B14), arg_multiplier);
}

// Source confidence: corroborated
inline shvi_status IS_VEHICLE_IN_BURNOUT(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x03F9F3B7C0AFD657), out, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_AI_CAN_USE_EXCLUSIVE_SEATS(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0598EEF1F76C2504), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_TRAIN_SPEED(
    shvi_context* context, shvi::natives::Vehicle arg_train, float arg_speed) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0833504420459440), arg_train, arg_speed);
}

// Source confidence: corroborated
inline shvi_status IS_ENTRY_POINT_FOR_SEAT_CLEAR(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Vehicle arg_vehicle,
    int32_t arg_seatIndex, bool arg_side, bool arg_onEnter, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0B5C14A87F22334D), out, arg_ped, arg_vehicle,
        arg_seatIndex, arg_side, arg_onEnter);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_BODY_HEALTH(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, float arg_value) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0D73985FAA33551B), arg_vehicle, arg_value);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_DIRT_LEVEL(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, float arg_dirtLevel) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x116EA2F58A73CB9F), arg_vehicle, arg_dirtLevel);
}

// Source confidence: corroborated
inline shvi_status SET_ALLOW_VEHICLE_EXPLODES_ON_CONTACT(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x12821C6072CDCF5F), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_CAN_ADJUST_GROUND_CLEARANCE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x12BF570B582320B2), arg_vehicle, arg_p1);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_HAS_BEEN_OWNED_BY_PLAYER(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_owned) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x12C6863A44A5C057), arg_vehicle, arg_owned);
}

// Source confidence: corroborated
inline shvi_status EXPLODE_VEHICLE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_isAudible,
    bool arg_isInvisible, shvi::natives::Entity arg_entity3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x13A896288A231261), arg_vehicle, arg_isAudible,
        arg_isInvisible, arg_entity3);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_DOOR_LATCHED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t arg_doorId, bool arg_p2,
    bool arg_p3, bool arg_p4) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x14CED5C3F9075DFD), arg_vehicle, arg_doorId,
        arg_p2, arg_p3, arg_p4);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_STEER_BIAS(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, float arg_value) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1611B03C7B2551EE), arg_vehicle, arg_value);
}

// Source confidence: corroborated
inline shvi_status SET_TRAIN_CRUISE_SPEED(
    shvi_context* context, shvi::natives::Vehicle arg_train, float arg_speed) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x169486C3FEFDE14D), arg_train, arg_speed);
}

// Source confidence: corroborated
inline shvi_status SET_DISABLE_RANDOM_TRAINS_THIS_FRAME(
    shvi_context* context, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x178990082BD779FC), arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_KEEP_ENGINE_ON_WHEN_ABANDONED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x17C5DC7CEAB64580), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_CAN_BE_VISIBLY_DAMAGED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_state) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x17EEABE3B407ECE5), arg_vehicle, arg_state);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_PETROL_TANK_HEALTH(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, float arg_health) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1C4136B3954D6E71), arg_vehicle, arg_health);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_STAYS_FROZEN_WHEN_CLEANED_UP(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x1F7F88DEDC5C5479), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_IS_STOLEN(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_isStolen) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x200DA36593CD037E), arg_vehicle, arg_isStolen);
}

// Source confidence: corroborated
inline shvi_status SET_ENABLE_VEHICLE_SLIPSTREAMING(
    shvi_context* context, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x20D901CF8C0E1B09), arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_DISABLE_SUPERDUMMY(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x2646BDFDE8E92878), arg_vehicle, arg_p1);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_ENGINE_ON(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_value, bool arg_instantly,
    bool arg_disableAutoStart) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x3465D18749B305EB), arg_vehicle, arg_value,
        arg_instantly, arg_disableAutoStart);
}

// Source confidence: corroborated
inline shvi_status IS_VEHICLE_SEAT_FREE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t arg_seatIndex,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x355B131B1FAD3E4E), out, arg_vehicle,
        arg_seatIndex);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_STRONG(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x36077FC254CEAAEA), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_DONT_ALLOW_PLAYER_TO_ENTER_VEHICLE_IF_LOCKED_FOR_PLAYER(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x36FC48F69C23E0DD), arg_vehicle, arg_p1);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_HANDBRAKE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x3B1668EF6E41AE51), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_DOOR_CONTROL(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t arg_doorId,
    int32_t arg_speed, float arg_angle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x457EB1302A80EF14), arg_vehicle, arg_doorId,
        arg_speed, arg_angle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_CAN_BREAK(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4B9B99EE3A1262A6), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_CAN_BE_TARGETTED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_state) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x4BB523E9FADAB45F), arg_vehicle, arg_state);
}

// Source confidence: corroborated
inline shvi_status SET_TRAIN_STOPS_FOR_STATIONS(
    shvi_context* context, shvi::natives::Vehicle arg_train, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x55E0FF6EBE7D3FC8), arg_train, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_FIXED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x562E51A9867EED7D), arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_DOORS_LOCKED_FOR_ALL_PLAYERS(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x56B70723DC7E6882), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_ENGINE_CAN_DEGRADE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x58E3D977B71B3EC8), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_DOOR_OPEN(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t arg_doorId, bool arg_loose,
    bool arg_openInstantly) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5B98DBEDAAF31C6D), arg_vehicle, arg_doorId,
        arg_loose, arg_openInstantly);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_HAS_STRONG_AXLES(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5BA55E03DADDAC37), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_DISABLE_VEHICLE_PETROL_TANK_DAMAGE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5DFFE3EBA86A0418), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_DOOR_BROKEN(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t arg_doorId,
    bool arg_deleteDoor) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5E39287F699930DF), arg_vehicle, arg_doorId,
        arg_deleteDoor);
}

// Source confidence: corroborated
inline shvi_status SET_BOAT_SINKS_WHEN_WRECKED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x5FEE15E29D592CE8), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_FORWARD_SPEED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, float arg_speed,
    bool arg_b2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x60ED09180606D50B), arg_vehicle, arg_speed,
        arg_b2);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_LOD_MULTIPLIER(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, float arg_multiplier) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x615133F0A0A1D4E4), arg_vehicle, arg_multiplier);
}

// Source confidence: corroborated
inline shvi_status BRING_VEHICLE_TO_HALT(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, float arg_distance,
    int32_t arg_duration, bool arg_b3, bool arg_p3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x61CD95DFD9F4170F), arg_vehicle, arg_distance,
        arg_duration, arg_b3, arg_p3);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_INDIVIDUAL_DOORS_LOCKED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t arg_doorId,
    int32_t arg_doorLockStatus) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x6A33BF09560E28AE), arg_vehicle, arg_doorId,
        arg_doorLockStatus);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_LIGHTS(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t arg_state) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x6AD351829D60F5F1), arg_vehicle, arg_state);
}

// Source confidence: corroborated
inline shvi_status IS_VEHICLE_STUCK_TIMER_UP(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t arg_p1, int32_t arg_ms,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6C6AFC3AE54568AC), out, arg_vehicle, arg_p1,
        arg_ms);
}

// Source confidence: corroborated
inline shvi_status GET_VEHICLE_ESTIMATED_MAX_SPEED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x6EAD60F401AD0CBB), out, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status SET_RANDOM_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME(
    shvi_context* context, float arg_multiplier) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x6F1E15F3E06E2BBB), arg_multiplier);
}

// Source confidence: corroborated
inline shvi_status RESET_VEHICLE_STUCK_TIMER(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle,
    int32_t arg_nullAttributes) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x70827749DCD674B9), arg_vehicle,
        arg_nullAttributes);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_PROVIDES_COVER(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_b1,
    bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x70E8DE0B9AD8EDB8), arg_vehicle, arg_b1,
        arg_toggle);
}

// Source confidence: corroborated
inline shvi_status REQUEST_VEHICLE_HIGH_DETAIL_MODEL(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x742DDCA87B47E108), arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_ENGINE_HEALTH(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, float arg_health) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x74B9AB107423A466), arg_vehicle, arg_health);
}

// Source confidence: corroborated
inline shvi_status SET_ALL_VEHICLE_GENERATORS_ACTIVE(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x775FD3DBC2A69191));
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_LIMIT_SPEED_WHEN_PLAYER_INACTIVE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x79114035708A6BE3), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status DELETE_ALL_TRAINS(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x7A0E80085CEDF5EC));
}

// Source confidence: corroborated
inline shvi_status SET_RANDOM_TRAINS(shvi_context* context, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x817D5675EEA93911), arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_VEHICLE_BODY_HEALTH(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x81CC3E91BDEEC47A), out, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_WHEELS_CAN_BREAK_OFF_WHEN_BLOW_UP(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x8654434E3B9D386C), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_VEHICLE_NUMBER_OF_PASSENGERS(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x8832864DA60C0E9A), out, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status MODIFY_VEHICLE_TOP_SPEED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, float arg_value) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x8B353295CA526C73), arg_vehicle, arg_value);
}

// Source confidence: corroborated
inline shvi_status IS_VEHICLE_STOPPED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x8CECADBE873CCEE5), out, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_UNDRIVEABLE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x8EC5D56B9177B454), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_PED_IN_VEHICLE_SEAT(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t arg_seatIndex,
    shvi::natives::Ped& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x8F49AC9944BF22DD), out, arg_vehicle,
        arg_seatIndex);
}

// Source confidence: corroborated
inline shvi_status GET_VEHICLE_PETROL_TANK_HEALTH(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x92AF6741E1A564CA), out, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_IS_CONSIDERED_BY_PLAYER(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x93A7DA1AAB7FF2C7), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_ALLOW_HOMING_MISSLE_LOCKON(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x957CF746EDBF17A6), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_EXPLODES_ON_HIGH_EXPLOSION_DAMAGE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x989E1E5C5BFD6C63), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_DRIVER_OF_VEHICLE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, shvi::natives::Ped& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x9C8175D8D69C4A3E), out, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status HAS_INSTANT_FILL_VEHICLE_POPULATION_FINISHED(
    shvi_context* context, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA1E703CED8FE2FE2), out);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_DOORS_SHUT(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_closeInstantly) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xA4EE0DA55B00329B), arg_vehicle,
        arg_closeInstantly);
}

// Source confidence: corroborated
inline shvi_status ARE_ANY_VEHICLE_SEATS_FREE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_b1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA5E49BD65F5BDBAF), out, arg_vehicle, arg_b1);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_NOT_STEALABLE_AMBIENTLY(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_p1) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xA654094DF6368F51), arg_vehicle, arg_p1);
}

// Source confidence: corroborated
inline shvi_status SET_BOAT_LOW_LOD_ANCHOR_DISTANCE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, float arg_value) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xAAF295601CD9EACD), arg_vehicle, arg_value);
}

// Source confidence: corroborated
inline shvi_status GET_VEHICLE_DOOR_LOCK_STATUS(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB0DB962C379802EB), out, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status SET_RANDOM_BOATS(shvi_context* context, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB1C924780BB2BB92), arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_TRAIN_CARRIAGE(
    shvi_context* context, shvi::natives::Vehicle arg_train, int32_t arg_trailerNumber,
    shvi::natives::Vehicle& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB3246CD32F04F6C5), out, arg_train,
        arg_trailerNumber);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_STOP_INSTANTLY_WHEN_PLAYER_INACTIVE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xB7AF8A9837B1EC7B), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_VEHICLE_ENGINE_HEALTH(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, float& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xBC4DDF7E6F240053), out, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status SET_DOOR_ALLOWED_TO_BE_BROKEN_OFF(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t arg_doorId,
    bool arg_isBreakable) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xBDD07FB3F7E04629), arg_vehicle, arg_doorId,
        arg_isBreakable);
}

// Source confidence: corroborated
inline shvi_status IS_VEHICLE_WINDOW_INTACT(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t arg_windowIndex,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xC1FA4ED3F186EF59), out, arg_vehicle,
        arg_windowIndex);
}

// Source confidence: corroborated
inline shvi_status IS_VEHICLE_DOOR_FULLY_OPEN(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t arg_doorId,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xC3856EF8851E6EEB), out, arg_vehicle, arg_doorId);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_EXCLUSIVE_DRIVER(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, shvi::natives::Ped arg_ped,
    int32_t arg_index) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC46B9C49394640ED), arg_vehicle, arg_ped,
        arg_index);
}

// Source confidence: corroborated
inline shvi_status SET_PARKED_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME(
    shvi_context* context, float arg_multiplier) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xC729E2B501205689), arg_multiplier);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_TYRES_CAN_BURST(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xCAEF901A142F5B16), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status INSTANTLY_FILL_VEHICLE_POPULATION(shvi_context* context) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xCFD94ED0E00FF24B));
}

// Source confidence: corroborated
inline shvi_status SET_DISABLE_VEHICLE_ENGINE_FIRES(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xD4F946A12EB911A0), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status IS_VEHICLE_ON_ALL_WHEELS(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xD69AB11FF2A2EE6A), out, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_DOOR_SHUT(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t arg_doorId,
    bool arg_closeInstantly) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE02F15F695C3DB46), arg_vehicle, arg_doorId,
        arg_closeInstantly);
}

// Source confidence: corroborated
inline shvi_status SET_FORCE_VEHICLE_ENGINE_DAMAGE_BY_BULLET(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE1E235938071D4EC), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_AUTOMATICALLY_ATTACHES(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_p1, bool arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE326BD21AFECAB6A), arg_vehicle, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status SET_DISABLE_VEHICLE_PETROL_TANK_FIRES(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xE64FB50048F67954), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status REMOVE_VEHICLE_WINDOW(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t arg_windowIndex) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xEA0D220E8BA0EA5D), arg_vehicle, arg_windowIndex);
}

// Source confidence: corroborated
inline shvi_status GET_VEHICLE_MAX_NUMBER_OF_PASSENGERS(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xEA19D1F9563AA0E3), out, arg_vehicle);
}

// Source confidence: corroborated
inline shvi_status IS_VEHICLE_DRIVEABLE(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_p1, bool arg_p2,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF09D8C864792D64E), out, arg_vehicle, arg_p1,
        arg_p2);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_DOORS_LOCKED(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle,
    int32_t arg_doorLockStatus) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xF8A2AA2669087595), arg_vehicle,
        arg_doorLockStatus);
}

// Source confidence: corroborated
inline shvi_status SET_BOAT_ANCHOR(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xFA46D9A65154FBB0), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_BOAT_REMAINS_ANCHORED_WHILE_PLAYER_IS_DRIVER(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_p1, bool arg_p2) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xFA65C858D7988E0C), arg_vehicle, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_HAS_UNBREAKABLE_LIGHTS(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xFD75FA0D36FC7AA1), arg_vehicle, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_WHEELS_CAN_BREAK(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_enabled) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xFD8A04887C6EC83B), arg_vehicle, arg_enabled);
}

// Source confidence: corroborated
inline shvi_status SET_VEHICLE_ON_GROUND_PROPERLY(
    shvi_context* context, shvi::natives::Vehicle arg_vehicle, bool arg_b1, int32_t arg_i2,
    bool arg_p1, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xFE1F80AD8D9CCCDA), out, arg_vehicle, arg_b1,
        arg_i2, arg_p1);
}

}  // namespace shvi::natives::VEHICLE

namespace shvi::natives::VOLUME {

// Source confidence: corroborated
inline shvi_status GET_VOLUME_LOCK_REQUEST_STATUS(
    shvi_context* context, int32_t arg_volLockRequestId, int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xBA0A7DFD4CC59FBC), out, arg_volLockRequestId);
}

}  // namespace shvi::natives::VOLUME

namespace shvi::natives::WEAPON {

// Source confidence: corroborated
inline shvi_status MAKE_PED_RELOAD(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x008104EC861E1AEE), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_PED_CURRENT_WEAPON_VISIBLE(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_deselectWeapon, bool arg_p3,
    bool arg_p4) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x0212658FF8DA5B33), arg_ped, arg_deselectWeapon,
        arg_p3, arg_p4);
}

// Source confidence: corroborated
inline shvi_status IS_PED_WEAPON_READY_TO_SHOOT(
    shvi_context* context, shvi::natives::Ped arg_ped, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x0D0D98B647F35D6B), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status IS_WEAPON_A_GUN(
    shvi_context* context, uint32_t arg_weaponHash, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x114246A28FA41D68), out, arg_weaponHash);
}

// Source confidence: corroborated
inline shvi_status GET_MAX_AMMO_IN_CLIP(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_weaponHash,
    int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x15769D055C723003), out, arg_ped, arg_weaponHash);
}

// Source confidence: corroborated
inline shvi_status MAKE_PED_DROP_WEAPON(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1, int32_t arg_attachPoint,
    bool arg_p3, bool arg_p4, shvi::natives::Entity& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x1AFD2C98310B39A2), out, arg_ped, arg_p1,
        arg_attachPoint, arg_p3, arg_p4);
}

// Source confidence: corroborated
inline shvi_status IS_PED_CARRYING_WEAPON(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_weaponHash,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2BD74AAD0D65E791), out, arg_ped, arg_weaponHash);
}

// Source confidence: corroborated
inline shvi_status IS_WEAPON_MELEE_WEAPON(
    shvi_context* context, uint32_t arg_weaponHash, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x2BDFBF256A6C7C23), out, arg_weaponHash);
}

// Source confidence: corroborated
inline shvi_status CLEAR_PED_LAST_WEAPON_DAMAGE(
    shvi_context* context, shvi::natives::Ped arg_ped) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x39A0971BF78270B4), arg_ped);
}

// Source confidence: corroborated
inline shvi_status SET_CURRENT_PED_VEHICLE_WEAPON(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_weaponHash,
    bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x3D3C62558A3AA67C), out, arg_ped, arg_weaponHash);
}

// Source confidence: corroborated
inline shvi_status SET_PED_INFINITE_AMMO_CLIP(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x494358BE0455E1F9), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status GET_WEAPON_OBJECT_FROM_PED(
    shvi_context* context, shvi::natives::Ped arg_ped, shvi::natives::Object& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x4BFA2EE339598764), out, arg_ped);
}

// Source confidence: corroborated
inline shvi_status GET_CURRENT_PED_WEAPON_ENTITY_INDEX(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_attachPoint,
    shvi::natives::Entity& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x650F4A03C4C6F56C), out, arg_ped, arg_attachPoint);
}

// Source confidence: corroborated
inline shvi_status GET_BEST_PED_WEAPON(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_p1, bool arg_p2,
    uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x7477751D7B7C1671), out, arg_ped, arg_p1, arg_p2);
}

// Source confidence: corroborated
inline shvi_status HAS_PED_GOT_WEAPON(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_weaponHash, int32_t arg_p2,
    bool arg_onlyCheckPlayerInventory, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x770BD74372134FD0), out, arg_ped, arg_weaponHash,
        arg_p2, arg_onlyCheckPlayerInventory);
}

// Source confidence: corroborated
inline shvi_status IS_WEAPON_RIFLE(
    shvi_context* context, uint32_t arg_weaponHash, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0x81403BDFF57DCE84), out, arg_weaponHash);
}

// Source confidence: corroborated
inline shvi_status SET_ALLOW_ANY_WEAPON_DROP(
    shvi_context* context, shvi::natives::Ped arg_ped, bool arg_toggle) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0x9827464987FCF387), arg_ped, arg_toggle);
}

// Source confidence: corroborated
inline shvi_status IS_WEAPON_VALID(
    shvi_context* context, uint32_t arg_weaponHash, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA30CCB4C6C838EE9), out, arg_weaponHash);
}

// Source confidence: corroborated
inline shvi_status IS_WEAPON_REVOLVER(
    shvi_context* context, uint32_t arg_weaponHash, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xA57DCD443DED0E2F), out, arg_weaponHash);
}

// Source confidence: corroborated
inline shvi_status GET_PED_AMMO_BY_TYPE(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_ammoTypeHash,
    int32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xAA86B93EC62DDFCE), out, arg_ped,
        arg_ammoTypeHash);
}

// Source confidence: corroborated
inline shvi_status SET_CURRENT_PED_WEAPON(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_weaponHash, bool arg_equipNow,
    int32_t arg_attachPoint, bool arg_p4, bool arg_p5, int32_t arg_i6) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xAB6883F352096D4D), arg_ped, arg_weaponHash,
        arg_equipNow, arg_attachPoint, arg_p4, arg_p5, arg_i6);
}

// Source confidence: corroborated
inline shvi_status GET_WEAPONTYPE_GROUP(
    shvi_context* context, uint32_t arg_weaponHash, uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xAE6600DA1235EB35), out, arg_weaponHash);
}

// Source confidence: corroborated
inline shvi_status IS_WEAPON_SHOTGUN(
    shvi_context* context, uint32_t arg_weaponHash, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xB1316A2A38AC79E8), out, arg_weaponHash);
}

// Source confidence: corroborated
inline shvi_status GET_PED_AMMO_TYPE_FROM_WEAPON(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_weaponHash,
    uint32_t& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xCD94608B80152C74), out, arg_ped, arg_weaponHash);
}

// Source confidence: corroborated
inline shvi_status IS_WEAPON_PISTOL(
    shvi_context* context, uint32_t arg_weaponHash, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xCE1125492239B0A1), out, arg_weaponHash);
}

// Source confidence: corroborated
inline shvi_status SET_PED_AMMO_BY_TYPE(
    shvi_context* context, shvi::natives::Ped arg_ped, uint32_t arg_ammoTypeHash, int32_t arg_ammo,
    uint32_t arg_hash3) noexcept {
    return shvi::native_detail::call_void(
        context, UINT64_C(1794606036), UINT64_C(0xEE189281A02E1E0F), arg_ped, arg_ammoTypeHash,
        arg_ammo, arg_hash3);
}

// Source confidence: corroborated
inline shvi_status IS_PED_ARMED(
    shvi_context* context, shvi::natives::Ped arg_ped, int32_t arg_typeFlags, bool& out) noexcept {
    return shvi::native_detail::call_result(
        context, UINT64_C(1794606036), UINT64_C(0xF5C1568E3496F097), out, arg_ped, arg_typeFlags);
}

}  // namespace shvi::natives::WEAPON

#endif  // SHVI_NATIVES_H
// clang-format on
