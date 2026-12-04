#include "menu.h"

#include <iostream>
#include <limits>
#include <stdexcept>

using gloss::Key;
using gloss::Menu;

namespace {
void check(bool result, const char* message) { if (!result) throw std::runtime_error(message); }

Menu at_row(int section, int row, bool connected = true) {
    Menu menu(connected);
    menu.toggle();
    for (int i = 0; i < section; ++i) menu.press(Key::down);
    menu.press(Key::accept);
    for (int i = 0; i < row; ++i) menu.press(Key::down);
    return menu;
}
void expect(Menu& menu, uint32_t id, int value) {
    auto result = menu.press(Key::accept);
    check(result && result->id == id && result->value == value, "menu dispatched the wrong command or value");
}
void run_tests() {
    struct Case { int section, row; uint32_t id; int initial, previous; };
    const Case commands[] = {
        {0,0,SHVI_TRAINER_HEAL,0,0}, {0,1,SHVI_TRAINER_SET_WANTED,0,5}, {0,2,SHVI_TRAINER_CLEAR_WANTED,0,0},
        {0,3,SHVI_TRAINER_NEVER_WANTED,0,1}, {1,0,SHVI_TRAINER_VEHICLE,0,8}, {2,0,SHVI_TRAINER_SET_HOUR,12,11},
        {2,1,SHVI_TRAINER_WEATHER,1,0}, {2,2,SHVI_TRAINER_PAUSE_CLOCK,0,1}, {2,3,SHVI_TRAINER_FREEZE_WEATHER,0,1},
        {3,0,SHVI_TRAINER_SAVE_POSITION,0,0}, {3,1,SHVI_TRAINER_RETURN_POSITION,0,0}, {3,2,SHVI_TRAINER_FORWARD,10,50}
    };
    for (const auto& c : commands) {
        auto menu = at_row(c.section, c.row);
        expect(menu, c.id, c.initial);
        check(!menu.press(Key::left), "selecting a value dispatched before confirmation");
        expect(menu, c.id, c.previous);
        menu.press(Key::right);
        expect(menu, c.id, c.initial);
        auto legacy = at_row(c.section, c.row, false);
        check(legacy.view({}).rows[c.row].disabled && !legacy.press(Key::accept), "legacy host accepted a command");
        check(!legacy.view({}).message.empty(), "missing read-only feedback");
    }
    auto info = at_row(4, 0, false);
    shvi_snapshot frame{2, SHVI_SNAPSHOT_VALID, 0, 0.0f, -42.5f, 0.75f, 0};
    auto rows = info.view(frame).rows;
    check(rows[0].detail == L"0" && rows[1].detail == L"0.00" && rows[2].detail == L"-42.50" && rows[3].detail == L"0.75", "lost valid snapshot values");
    frame.state = SHVI_SNAPSHOT_NO_PLAYER;
    check(info.view(frame).rows[1].detail == L"无角色", "missing player shown as valid coordinates");
    frame.state = SHVI_SNAPSHOT_UNAVAILABLE;
    check(info.view(frame).rows[0].detail == L"暂无读数", "unknown player shown as valid");
    frame.state = SHVI_SNAPSHOT_VALID;
    frame.z = std::numeric_limits<float>::quiet_NaN();
    check(info.view(frame).rows[1].detail == L"暂无读数", "nonfinite position shown as valid");
    auto settings = at_row(5, 0, false);
    check(settings.view({}).dark, "unexpected initial theme");
    settings.press(Key::accept);
    settings.press(Key::back);
    check(!settings.view({}).dark && settings.view({}).selected == 5, "lost theme or parent selection");
    settings.press(Key::down);
    check(settings.view({}).selected == 0, "menu did not wrap down");
    settings.press(Key::up);
    check(settings.view({}).selected == 5, "menu did not wrap up");
    settings.press(Key::back);
    check(!settings.open && !settings.press(Key::accept), "closed menu accepted input");
    settings.toggle();
    check(settings.view({}).selected == 5 && !settings.view({}).dark, "reopening lost local preferences");
}
}
int main() {
    try { run_tests(); }
    catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
    std::cout << "All 12 actions, read-only mode, snapshots, navigation and themes passed.\n";
}
