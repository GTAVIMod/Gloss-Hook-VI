#pragma once

#include "shvi/trainer.h"

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace gloss {

enum class Page { home, player, vehicles, world, teleport, info, settings };
enum class Key { up, down, left, right, accept, back };
struct Command { uint32_t id; int32_t value; };
struct Row {
    std::wstring label, detail;
    bool disabled = false;
    bool submenu = false;
};
struct View {
    std::wstring title, message;
    std::vector<Row> rows;
    int selected = 0;
    bool dark = true;
    bool connected = false;
};

class Menu {
public:
    explicit Menu(bool connected) : connected_(connected) {}
    bool open = false;
    void toggle();
    bool showing_info() const { return page_ == Page::info; }
    std::optional<Command> press(Key key);
    View view(const shvi_snapshot& frame) const;
    void set_message(std::wstring message);
    void clear_message() { message_.clear(); }
    bool has_message() const { return !message_.empty(); }
private:
    Page page_ = Page::home;
    int selected_ = 0;
    int home_selection_ = 0;
    int wanted_ = 0, vehicle_ = 0, hour_ = 12, weather_ = 1, distance_ = 10;
    std::array<bool, SHVI_TRAINER_FREEZE_WEATHER + 1> requested_on_{};
    bool dark_ = true;
    bool connected_;
    std::wstring message_;
};
} // namespace gloss
