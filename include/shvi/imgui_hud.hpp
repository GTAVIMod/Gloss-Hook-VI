#pragma once

#include "shvi/hud.h"
#include <imgui.h>

#include <algorithm>
#include <cfloat>

namespace shvi {

// Call in the host's ImGui frame, between NewFrame() and Render(). This uses the
// host's own font atlas, viewport, theme and draw list. No input or focus is taken.
inline shvi_status draw_imgui_hud_text(const uint64_t* args, uint32_t count) {
    if (!args || count != 2 || !args[0] || !args[1] || args[1] > SHVI_HUD_TEXT_MAX_BYTES)
        return SHVI_INVALID_ARGUMENT;
    if (!ImGui::GetCurrentContext()) return SHVI_NOT_FOUND;
    const auto* view = ImGui::GetMainViewport();
    if (view->WorkSize.x <= 0 || view->WorkSize.y <= 0) return SHVI_NOT_FOUND;

    const auto* text = reinterpret_cast<const char*>(static_cast<uintptr_t>(args[0]));
    const auto* end = text + args[1];
    const auto& style = ImGui::GetStyle();
    const float font_size = (std::max)(ImGui::GetFontSize(), view->WorkSize.y / 55.0f);
    auto* font = ImGui::GetFont();
    const ImVec2 size = font->CalcTextSizeA(font_size, FLT_MAX, 0, text, end);
    const ImVec2 padding{font_size * 0.75f, font_size * 0.45f};
    const ImVec2 margin{(std::max)(style.DisplaySafeAreaPadding.x, view->WorkSize.x * 0.025f),
                        (std::max)(style.DisplaySafeAreaPadding.y, view->WorkSize.y * 0.025f)};
    const ImVec2 corner{view->WorkPos.x + view->WorkSize.x - margin.x,
                        view->WorkPos.y + view->WorkSize.y - margin.y};
    const ImVec2 origin{corner.x - size.x - 2 * padding.x, corner.y - size.y - 2 * padding.y};
    const float radius = font_size * 0.3f;
    ImVec4 background = style.Colors[ImGuiCol_WindowBg];
    background.w = 0.94f;

    auto* draw = ImGui::GetForegroundDrawList();
    draw->PushClipRect(view->WorkPos, ImVec2(view->WorkPos.x + view->WorkSize.x,
                                             view->WorkPos.y + view->WorkSize.y), true);
    draw->AddRectFilled(origin, corner, ImGui::GetColorU32(background), radius);
    draw->AddRect(origin, corner, ImGui::GetColorU32(ImGuiCol_Border), radius);
    draw->AddText(font, font_size, ImVec2(origin.x + padding.x, origin.y + padding.y),
                  ImGui::GetColorU32(ImGuiCol_Text), text, end);
    draw->PopClipRect();
    return SHVI_OK;
}

} // namespace shvi
