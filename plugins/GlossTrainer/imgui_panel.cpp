#include "imgui_panel.h"
#include "vendor/imgui/imgui.h"
#include "vendor/imgui/trainer_font/subset.h"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <limits>
#include <mutex>
#include <string_view>
#include <utility>

namespace gloss {
namespace {
constexpr float panel_width = 416.0f;
constexpr float row_height = 45.0f;
constexpr ImTextureID atlas_id = 1;
constexpr char navigation[] = u8"↑ ↓ 选择     ← → 调整     Enter 确认";
constexpr char close_hint[] = u8"Esc 返回     F5 关闭";

struct Palette {
    ImU32 background, line, text, muted, accent, selection;
};
constexpr Palette night{IM_COL32(22, 28, 35, 255),    IM_COL32(38, 48, 59, 255),
                        IM_COL32(240, 244, 244, 255), IM_COL32(167, 178, 188, 255),
                        IM_COL32(255, 172, 120, 255), IM_COL32(69, 54, 46, 255)};
constexpr Palette day{IM_COL32(250, 248, 244, 255), IM_COL32(230, 226, 219, 255), IM_COL32(37, 43, 48, 255),
                      IM_COL32(86, 96, 106, 255),   IM_COL32(151, 67, 33, 255),   IM_COL32(250, 230, 215, 255)};

// The four ImGui core files in this plugin share a current-context pointer.
std::mutex context_mutex;
struct RestoreContext {
    ImGuiContext* previous = ImGui::GetCurrentContext();
    ~RestoreContext() {
        ImGui::SetCurrentContext(previous);
    }
};

std::string utf8(const std::wstring& text) {
    if (text.empty())
        return {};
    const int length = static_cast<int>(text.size());
    const int bytes = WideCharToMultiByte(CP_UTF8, 0, text.data(), length, nullptr, 0, nullptr, nullptr);
    std::string result(bytes, '\0');
    if (bytes)
        WideCharToMultiByte(CP_UTF8, 0, text.data(), length, result.data(), bytes, nullptr, nullptr);
    return result;
}

std::filesystem::path windows_fonts() {
    wchar_t path[MAX_PATH];
    const UINT length = GetWindowsDirectoryW(path, MAX_PATH);
    if (!length || length >= MAX_PATH)
        return {};
    return std::filesystem::path(path) / L"Fonts";
}

struct Face {
    const wchar_t* file;
    int index = 0;
};
constexpr Face regular_faces[] = {{L"msyh.ttc", 1}, {L"msyh.ttf"},          {L"Deng.ttf"},   {L"simhei.ttf"},
                                  {L"simsun.ttc"},  {L"NotoSansSC-VF.ttf"}, {L"segoeui.ttf"}};
constexpr Face bold_faces[] = {{L"msyhbd.ttc", 1}, {L"msyhbd.ttf"}, {L"Dengb.ttf"},   {L"simhei.ttf"},
                               {L"msyh.ttc", 1},   {L"simsun.ttc"}, {L"segoeuib.ttf"}};
constexpr Face brand_faces[] = {{L"segoeuib.ttf"}, {L"arialbd.ttf"}};

template <size_t Count>
ImFont* system_font(ImFontAtlas& atlas, const std::filesystem::path& dir, const Face (&faces)[Count],
                    float size, const ImWchar* ranges) {
    if (dir.empty())
        return nullptr;
    for (const Face& face : faces) {
        std::ifstream file(dir / face.file, std::ios::binary | std::ios::ate);
        const std::streamoff length = file.tellg();
        if (length <= 100 || length > (std::numeric_limits<int>::max)())
            continue;
        // Transfer ownership to ImGui. Unreadable optional Windows fonts are skipped before touching the atlas.
        void* bytes = ImGui::MemAlloc(static_cast<size_t>(length));
        if (!bytes)
            return nullptr;
        file.seekg(0);
        if (!file.read(static_cast<char*>(bytes), length)) {
            ImGui::MemFree(bytes);
            continue;
        }
        ImFontConfig cfg;
        cfg.FontNo = face.index;
        return atlas.AddFontFromMemoryTTF(bytes, static_cast<int>(length), size, &cfg, ranges);
    }
    return nullptr;
}

template <size_t Count>
ImFont* menu_font(ImFontAtlas& atlas, const std::filesystem::path& dir, const Face (&faces)[Count], float size,
                  const ImWchar* ranges) {
    ImFont* primary = system_font(atlas, dir, faces, size, ranges);
    ImFontConfig fallback;
    fallback.MergeMode = primary != nullptr;
    return atlas.AddFontFromMemoryCompressedBase85TTF(fallback_font::data_compressed_data_base85, size,
                                                      &fallback, fallback_font::glyph_ranges);
}

struct Fonts {
    ImFont* regular = nullptr;
    ImFont* bold = nullptr;
    ImFont* brand = nullptr;
    ImFontGlyphRangesBuilder requested;
    bool dirty = true;

    Fonts() {
        requested.AddRanges(fallback_font::glyph_ranges);
    }

    void include(const std::wstring& text) {
        for (size_t i = 0; i < text.size(); ++i) {
            unsigned code = text[i];
            if (code >= 0xd800 && code <= 0xdbff && i + 1 < text.size()) {
                const unsigned low = text[i + 1];
                if (low >= 0xdc00 && low <= 0xdfff) {
                    code = 0x10000 + ((code - 0xd800) << 10) + low - 0xdc00;
                    ++i;
                }
            }
            if (code > IM_UNICODE_CODEPOINT_MAX || (code >= 0xd800 && code <= 0xdfff))
                code = IM_UNICODE_CODEPOINT_INVALID;
            if (!requested.GetBit(code)) {
                requested.AddChar(static_cast<ImWchar>(code));
                dirty = true;
            }
        }
    }

    bool prepare(ImFontAtlas& atlas, const View& view) {
        include(view.title);
        include(view.message);
        for (const Row& row : view.rows) {
            include(row.label);
            include(row.detail);
        }
        if (!dirty)
            return true;

        atlas.Clear();
        atlas.Flags = ImFontAtlasFlags_NoMouseCursors | ImFontAtlasFlags_NoBakedLines;
        ImVector<ImWchar> ranges;
        requested.BuildRanges(&ranges);
        const auto dir = windows_fonts();
        regular = menu_font(atlas, dir, regular_faces, 19, ranges.Data);
        bold = menu_font(atlas, dir, bold_faces, 22, ranges.Data);
        static constexpr ImWchar latin[] = {32, 126, 0};
        brand = system_font(atlas, dir, brand_faces, 37, latin);
        if (!brand)
            brand = atlas.AddFontFromMemoryCompressedBase85TTF(fallback_font::data_compressed_data_base85, 37,
                                                               nullptr, latin);
        if (!regular || !bold || !brand || !atlas.Build()) {
            atlas.Clear();
            return false;
        }
        atlas.SetTexID(atlas_id);
        // Keep the baked Alpha8 atlas and glyph metrics. Release the multi-megabyte TTC sources.
        atlas.ClearInputData();
        dirty = false;
        return true;
    }
};

void text(ImDrawList& list, ImFont* font, float size, float left, float right, float center_y, ImU32 color,
          std::string_view value, bool right_align = false) {
    if (value.empty())
        return;
    const char* begin = value.data();
    const char* end = begin + value.size();
    float width = font->CalcTextSizeA(size, FLT_MAX, 0, begin, end).x;
    const float available = right - left;
    constexpr char ellipsis[] = u8"…";
    const bool clipped = width > available;
    float suffix_width = 0;
    if (clipped) {
        suffix_width = font->CalcTextSizeA(size, FLT_MAX, 0, ellipsis).x;
        if (suffix_width > available)
            return;
        const char* prefix_end = begin;
        width = font->CalcTextSizeA(size, available - suffix_width, 0, begin, end, &prefix_end).x;
        end = prefix_end;
    }
    const float x = right_align ? right - width - suffix_width : left;
    const float y = std::floor(center_y - size * 0.5f);
    list.AddText(font, size, {x, y}, color, begin, end);
    if (clipped)
        list.AddText(font, size, {x + width, y}, color, ellipsis);
}

void draw_menu(const View& view, const Fonts& fonts, const Palette& c, float height) {
    ImDrawList& list = *ImGui::GetForegroundDrawList();
    list.AddRectFilled({23, 27}, {29, 52}, c.accent);
    list.AddRectFilled({32, 27}, {47, 33}, c.accent);
    list.AddRectFilled({32, 46}, {47, 52}, c.accent);
    list.AddRectFilled({42, 39}, {47, 51}, c.accent);
    text(list, fonts.brand, 37, 60, 263, 39, c.text, "GlossTrainer");
    text(list, fonts.regular, 18, 265, 393, 39, c.muted, view.connected ? u8"●  已连接" : u8"○  只读模式",
         true);
    list.AddRectFilled({22, 77}, {394, 78}, c.line);
    text(list, fonts.bold, 25, 22, 316, 103, c.text, utf8(view.title));
    const auto index = view.rows.empty() ? 0 : static_cast<int64_t>(view.selected) + 1;
    const std::string position = std::to_string(index) + " / " + std::to_string(view.rows.size());
    text(list, fonts.regular, 20, 320, 394, 103, c.muted, position, true);
    for (size_t i = 0; i < view.rows.size(); ++i) {
        const Row& row = view.rows[i];
        const float y = 125 + row_height * static_cast<float>(i);
        const bool selected = view.selected >= 0 && i == static_cast<size_t>(view.selected);
        if (selected) {
            list.AddRectFilled({12, y}, {405, y + 42}, c.selection, 7);
            list.AddRectFilled({14, y + 12}, {17, y + 30}, c.accent);
        }
        text(list, fonts.bold, 22, 31, 211, y + 21, row.disabled ? c.muted : c.text, utf8(row.label));
        text(list, fonts.regular, 19, 211, row.submenu ? 364.0f : 385.0f, y + 21, c.muted, utf8(row.detail),
             true);
        if (row.submenu)
            text(list, fonts.regular, 25, 370, 386, y + 21, selected ? c.accent : c.muted, u8"›", true);
    }
    list.AddRectFilled({22, height - 74}, {394, height - 73}, c.line);
    if (view.message.empty())
        text(list, fonts.regular, 18, 23, 394, height - 51, c.muted, navigation);
    else
        text(list, fonts.regular, 18, 23, 394, height - 51, c.accent, utf8(view.message));
    text(list, fonts.regular, 18, 23, 394, height - 25, c.muted, close_hint);
}

struct AtlasPixels {
    const uint8_t* data;
    int width, height;

    // Coordinates are in texels with (0, 0) at the center of the first texel.
    float sample(double u, double v) const {
        u = std::clamp(u, 0.0, static_cast<double>(width - 1));
        v = std::clamp(v, 0.0, static_cast<double>(height - 1));
        const int x = static_cast<int>(u), y = static_cast<int>(v);
        const int x1 = std::min(x + 1, width - 1), y1 = std::min(y + 1, height - 1);
        const float fx = static_cast<float>(u - x), fy = static_cast<float>(v - y);
        const uint8_t* top = data + y * width;
        const uint8_t* bottom = data + y1 * width;
        const float a = top[x] + fx * (top[x1] - top[x]);
        const float b = bottom[x] + fx * (bottom[x1] - bottom[x]);
        return a + fy * (b - a);
    }
};

constexpr int subpixel = 256;
struct Vertex {
    int x, y;
    float u, v;
    ImU32 color;
};
Vertex project(const ImDrawVert& vert, const ImDrawData& draw, const AtlasPixels& tex) {
    const auto& p = draw.DisplayPos;
    const auto& s = draw.FramebufferScale;
    return {static_cast<int>(std::lround((vert.pos.x - p.x) * s.x * subpixel)),
            static_cast<int>(std::lround((vert.pos.y - p.y) * s.y * subpixel)), vert.uv.x * tex.width - 0.5f,
            vert.uv.y * tex.height - 0.5f, vert.col};
}

// Quantize shared vertices once per triangle. The top-left rule makes exactly one triangle
// own each shared sample, including the diagonal through an antialiased glyph quad.
struct Edge {
    int64_t dx, dy;
    int x, y;
    bool inclusive;
    Edge(const Vertex& from, const Vertex& to)
        : dx(static_cast<int64_t>(to.x) - from.x), dy(static_cast<int64_t>(to.y) - from.y), x(from.x),
          y(from.y), inclusive(dy < 0 || (dy == 0 && dx > 0)) {}
    int64_t at(int px, int py) const {
        return dx * (py - y) - dy * (px - x);
    }
    bool inside(int64_t value) const {
        return value > 0 || (value == 0 && inclusive);
    }
};
struct Clip {
    int x0, y0, x1, y1;
};

int channel(ImU32 color, int shift) {
    return (color >> shift) & 255;
}

void triangle(PanelImage& dst, const AtlasPixels& tex, const Clip& clip, Vertex a, Vertex b, Vertex c) {
    int64_t area = Edge(a, b).at(c.x, c.y);
    if (!area)
        return;
    if (area < 0) {
        std::swap(b, c);
        area = -area;
    }
    const int x0 = std::max(clip.x0, std::min({a.x, b.x, c.x}) / subpixel);
    const int y0 = std::max(clip.y0, std::min({a.y, b.y, c.y}) / subpixel);
    const int x1 = std::min(clip.x1, (std::max({a.x, b.x, c.x}) + subpixel - 1) / subpixel);
    const int y1 = std::min(clip.y1, (std::max({a.y, b.y, c.y}) + subpixel - 1) / subpixel);
    if (x0 >= x1 || y0 >= y1)
        return;

    const Edge e0(b, c), e1(c, a), e2(a, b);
    const float inv_area = 1.0f / static_cast<float>(area);
    const bool constant_uv = a.u == b.u && a.u == c.u && a.v == b.v && a.v == c.v;
    const float coverage = constant_uv ? tex.sample(a.u, a.v) : 0.0f;
    const bool constant_color = a.color == b.color && a.color == c.color;
    for (int y = y0; y < y1; ++y) {
        const int px = x0 * subpixel + subpixel / 2, py = y * subpixel + subpixel / 2;
        int64_t w0 = e0.at(px, py), w1 = e1.at(px, py), w2 = e2.at(px, py);
        uint8_t* pixel = dst.rgba.data() + (static_cast<size_t>(y) * dst.width + x0) * 4;
        for (int x = x0; x < x1;
             ++x, pixel += 4, w0 -= e0.dy * subpixel, w1 -= e1.dy * subpixel, w2 -= e2.dy * subpixel) {
            if (!e0.inside(w0) || !e1.inside(w1) || !e2.inside(w2))
                continue;
            const float wb = static_cast<float>(w1) * inv_area, wc = static_cast<float>(w2) * inv_area;
            auto interpolate = [&](float va, float vb, float vc) {
                return va + wb * (vb - va) + wc * (vc - va);
            };
            auto color = [&](int shift) {
                const int base = channel(a.color, shift);
                return constant_color
                           ? base
                           : static_cast<int>(interpolate(static_cast<float>(base),
                                                          static_cast<float>(channel(b.color, shift)),
                                                          static_cast<float>(channel(c.color, shift))) +
                                              0.5f);
            };
            // Keep the fractional UV independent of an individual glyph's location after an atlas repack.
            auto uv = [&](float va, float vb, float vc) {
                return static_cast<double>(va) + static_cast<double>(wb) * (vb - va) +
                       static_cast<double>(wc) * (vc - va);
            };
            const float mask = constant_uv ? coverage : tex.sample(uv(a.u, b.u, c.u), uv(a.v, b.v, c.v));
            const int alpha = static_cast<int>(mask * color(IM_COL32_A_SHIFT) / 255.0f + 0.5f);
            if (!alpha)
                continue;
            auto blend = [&](int dest, int shift) {
                return static_cast<uint8_t>((alpha * color(shift) + (255 - alpha) * dest + 127) / 255);
            };
            pixel[0] = blend(pixel[0], IM_COL32_R_SHIFT);
            pixel[1] = blend(pixel[1], IM_COL32_G_SHIFT);
            pixel[2] = blend(pixel[2], IM_COL32_B_SHIFT);
        }
    }
}

bool rasterize(const ImDrawData& draw, const AtlasPixels& tex, ImU32 background, PanelImage& dst) {
    dst.rgba.resize(static_cast<size_t>(dst.width) * dst.height * 4);
    for (size_t i = 0; i < dst.rgba.size(); i += 4) {
        dst.rgba[i] = static_cast<uint8_t>(channel(background, IM_COL32_R_SHIFT));
        dst.rgba[i + 1] = static_cast<uint8_t>(channel(background, IM_COL32_G_SHIFT));
        dst.rgba[i + 2] = static_cast<uint8_t>(channel(background, IM_COL32_B_SHIFT));
        dst.rgba[i + 3] = 255;
    }
    auto scissor = [](float position, float origin, float scale, uint32_t extent) {
        const float edge = std::ceil((position - origin) * scale - 0.5f);
        return static_cast<int>(std::clamp(edge, 0.0f, static_cast<float>(extent)));
    };
    for (const ImDrawList* list : draw.CmdLists) {
        for (const ImDrawCmd& cmd : list->CmdBuffer) {
            // A panel emits only the font atlas (including its white solid-fill texel).
            if (cmd.UserCallback || cmd.GetTexID() != atlas_id)
                return false;
            const Clip clip{scissor(cmd.ClipRect.x, draw.DisplayPos.x, draw.FramebufferScale.x, dst.width),
                            scissor(cmd.ClipRect.y, draw.DisplayPos.y, draw.FramebufferScale.y, dst.height),
                            scissor(cmd.ClipRect.z, draw.DisplayPos.x, draw.FramebufferScale.x, dst.width),
                            scissor(cmd.ClipRect.w, draw.DisplayPos.y, draw.FramebufferScale.y, dst.height)};
            const ImDrawIdx* indices = list->IdxBuffer.Data + cmd.IdxOffset;
            const ImDrawVert* verts = list->VtxBuffer.Data + cmd.VtxOffset;
            for (unsigned i = 0; i < cmd.ElemCount; i += 3) {
                triangle(dst, tex, clip, project(verts[indices[i]], draw, tex),
                         project(verts[indices[i + 1]], draw, tex), project(verts[indices[i + 2]], draw, tex));
            }
        }
    }
    return true;
}

// Area-average a reduced panel. Point sampling thin CJK strokes at fractional scales can drop entire strokes.
PanelImage reduce(const PanelImage& source, uint32_t width, uint32_t height) {
    PanelImage out{width, height, {}};
    out.rgba.resize(static_cast<size_t>(width) * height * 4);
    const double sx = static_cast<double>(source.width) / width,
                 sy = static_cast<double>(source.height) / height;
    for (uint32_t y = 0; y < height; ++y) {
        const double top = y * sy, bottom = std::min((y + 1) * sy, static_cast<double>(source.height));
        for (uint32_t x = 0; x < width; ++x) {
            const double left = x * sx, right = std::min((x + 1) * sx, static_cast<double>(source.width));
            double rgb[3]{};
            for (uint32_t j = static_cast<uint32_t>(top); j < bottom; ++j) {
                const double wy = std::min(bottom, j + 1.0) - std::max(top, static_cast<double>(j));
                for (uint32_t i = static_cast<uint32_t>(left); i < right; ++i) {
                    const double wx = std::min(right, i + 1.0) - std::max(left, static_cast<double>(i));
                    const uint8_t* texel = &source.rgba[(static_cast<size_t>(j) * source.width + i) * 4];
                    for (int k = 0; k < 3; ++k)
                        rgb[k] += texel[k] * wx * wy;
                }
            }
            uint8_t* pixel = &out.rgba[(static_cast<size_t>(y) * width + x) * 4];
            for (int k = 0; k < 3; ++k)
                pixel[k] = static_cast<uint8_t>(rgb[k] / (sx * sy) + 0.5);
            pixel[3] = 255;
        }
    }
    return out;
}

uint32_t inner_extent(uint32_t viewport) {
    // Preserve a 12-pixel margin on normal windows and some usable area on very small ones.
    return viewport - 2 * std::min(12u, viewport / 8);
}
} // namespace

struct ImGuiPanel::State {
    ImGuiContext* context = nullptr;
    Fonts fonts;
};

ImGuiPanel::ImGuiPanel() = default;

ImGuiPanel::~ImGuiPanel() {
    std::lock_guard<std::mutex> lock(context_mutex);
    if (state_ && state_->context)
        ImGui::DestroyContext(state_->context);
    state_.reset();
}

bool ImGuiPanel::render(const View& view, uint32_t viewport_width, uint32_t viewport_height,
                        PanelImage& image) {
    if (!viewport_width || !viewport_height)
        return false;
    const float height = 210 + row_height * static_cast<float>(view.rows.size());
    const float scale =
        std::min({1.0f, inner_extent(viewport_width) / panel_width, inner_extent(viewport_height) / height});
    const uint32_t width = std::max(1u, static_cast<uint32_t>(std::floor(panel_width * scale)));
    const uint32_t output_height = std::max(1u, static_cast<uint32_t>(std::floor(height * scale)));

    std::lock_guard<std::mutex> lock(context_mutex);
    RestoreContext restore;
    if (!state_)
        state_ = std::make_unique<State>();
    if (!state_->context) {
        IMGUI_CHECKVERSION();
        state_->context = ImGui::CreateContext();
        ImGui::SetCurrentContext(state_->context);
        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = io.LogFilename = nullptr;
        io.BackendRendererName = "gloss_panel_rgba8";
        io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;
    } else {
        ImGui::SetCurrentContext(state_->context);
    }
    ImGuiIO& io = ImGui::GetIO();
    if (!state_->fonts.prepare(*io.Fonts, view))
        return false;
    io.DisplaySize = {panel_width, height};
    // Rasterize at up to 2x the destination resolution to filter downscaled text without an unbounded
    // intermediate.
    const float raster_scale = std::min(1.0f, 2 * scale);
    PanelImage raster;
    raster.width = std::max(width, static_cast<uint32_t>(std::floor(panel_width * raster_scale)));
    raster.height = std::max(output_height, static_cast<uint32_t>(std::floor(height * raster_scale)));
    io.DisplayFramebufferScale = {raster.width / panel_width, raster.height / height};
    const Palette& palette = view.dark ? night : day;
    ImGui::NewFrame();
    try {
        draw_menu(view, state_->fonts, palette, height);
    } catch (...) {
        ImGui::EndFrame();
        throw;
    }
    ImGui::Render();
    const ImDrawData* draw = ImGui::GetDrawData();
    if (!draw || !draw->Valid || !draw->TotalIdxCount)
        return false;
    const AtlasPixels atlas{io.Fonts->TexPixelsAlpha8, io.Fonts->TexWidth, io.Fonts->TexHeight};
    if (!rasterize(*draw, atlas, palette.background, raster))
        return false;
    if (raster.width == width && raster.height == output_height)
        image = std::move(raster);
    else
        image = reduce(raster, width, output_height);
    return true;
}

} // namespace gloss
