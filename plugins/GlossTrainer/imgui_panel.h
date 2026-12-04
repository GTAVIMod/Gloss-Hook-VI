#pragma once

#include "menu.h"

#include <cstdint>
#include <memory>
#include <vector>

namespace gloss {

struct PanelImage {
    uint32_t width = 0, height = 0;
    std::vector<uint8_t> rgba; // Top-down, four bytes per pixel, alpha always 255.
};

class ImGuiPanel {
  public:
    ImGuiPanel();
    ~ImGuiPanel();

    // Call on a View or viewport change. The caller caches the result and places it in the viewport.
    // On failure the previously returned image remains valid.
    bool render(const View& view, uint32_t viewport_width, uint32_t viewport_height, PanelImage& image);

  private:
    struct State;
    std::unique_ptr<State> state_;
};

} // namespace gloss
