#include "imgui_panel.h"
#include "natives.h"
#include "shvi/overlay.h"

#include <windows.h>
#include <algorithm>
#include <array>
#include <chrono>
#include <condition_variable>
#include <iterator>
#include <memory>
#include <mutex>
#include <thread>

namespace gloss {
namespace {
constexpr shvi_snapshot unavailable{0, SHVI_SNAPSHOT_UNAVAILABLE, 0, 0, 0, 0, 0};

HWND foreground_game()
{
    const HWND window = GetForegroundWindow();
    DWORD pid = 0;
    wchar_t name[64]{};
    if (!window || !GetWindowThreadProcessId(window, &pid) || pid != GetCurrentProcessId() ||
        IsIconic(window) || !GetClassNameW(window, name, static_cast<int>(std::size(name))) ||
        wcscmp(name, L"sgaWindowClass") != 0) return nullptr;
    return window;
}

struct Session {
    explicit Session(shvi_trainer_command_fn command) : dispatch(command), menu(command != nullptr) {}
    ~Session()
    {
        {
            std::lock_guard<std::mutex> lock(mutex);
            stopping = true;
        }
        wake.notify_one();
        if (input.joinable()) input.join();
    }

    const shvi_trainer_command_fn dispatch;
    std::mutex mutex;
    std::condition_variable wake;
    std::thread input;
    bool stopping = false;
    Menu menu;
    HWND previous_game = nullptr;
    std::array<bool, 7> held{};
    std::array<ULONGLONG, 7> next_repeat{};
    bool f4_held = false, awaiting = false;
    std::vector<std::wstring> last_info_values;
    ULONGLONG message_expires = 0, received = 0, next_readout = 0;
    shvi_snapshot frame = unavailable;
    std::optional<Command> pending;
    uint64_t view_revision = 1;

    // Only the serialized presentation callback owns these objects.
    std::unique_ptr<ImGuiPanel> renderer;
    PanelImage image{};
    uint32_t last_width = 0, last_height = 0;
    uint64_t rendered_view = 0, pixel_revision = 0;

    void notify(const wchar_t* text, ULONGLONG now)
    {
        menu.set_message(text);
        message_expires = now + 2600;
        ++view_revision;
    }

    void tick()
    {
        const HWND game = foreground_game();
        const bool focus_changed = game != previous_game;
        previous_game = game;
        const bool f4 = game && (GetAsyncKeyState(VK_F4) & 0x8000);
        if ((focus_changed || (f4 && !f4_held)) && menu.open) {
            menu.toggle();
            ++view_revision;
        }
        f4_held = f4;
        if (!game) return;

        constexpr int keys[][3] = {{VK_F5}, {VK_UP,VK_NUMPAD8}, {VK_DOWN,VK_NUMPAD2},
            {VK_LEFT,VK_NUMPAD4}, {VK_RIGHT,VK_NUMPAD6}, {VK_RETURN,VK_NUMPAD5}, {VK_ESCAPE,VK_BACK,VK_NUMPAD0}};
        constexpr Key actions[] = {Key::up, Key::down, Key::left, Key::right, Key::accept, Key::back};
        const auto now = GetTickCount64();
        bool prime = focus_changed || f4;
        for (size_t i = 0; i < std::size(keys); ++i) {
            bool down = false;
            for (int key : keys[i]) {
                if (key && (GetAsyncKeyState(key) & 0x8000)) down = true;
            }
            bool fire = down && !held[i];
            if (fire) next_repeat[i] = now + 370;
            else if (down && i >= 1 && i <= 4 && now >= next_repeat[i]) {
                fire = true;
                next_repeat[i] = now + 130;
            }
            held[i] = down;
            if (prime || !fire) continue;
            if (i == 0) {
                menu.toggle();
                ++view_revision;
                prime = true;
            } else if (menu.open) {
                auto action = menu.press(actions[i - 1]);
                if (action) {
                    if (!awaiting) {
                        awaiting = true;
                        pending = *action;
                    }
                    notify(L"正在等待游戏帧", now);
                } else if (menu.has_message()) {
                    message_expires = now + 2600;
                }
                ++view_revision;
            }
        }
        if (menu.has_message() && now >= message_expires) {
            menu.clear_message();
            ++view_revision;
        }
        if (menu.open && menu.showing_info() && now >= next_readout) {
            next_readout = now + 200;
            const auto current = menu.view(frame.state == SHVI_SNAPSHOT_VALID && now - received > 2000 ? unavailable : frame);
            std::vector<std::wstring> values;
            values.reserve(current.rows.size());
            for (const auto& row : current.rows) values.push_back(row.detail);
            if (values != last_info_values) {
                last_info_values = std::move(values);
                ++view_revision;
            }
        }
    }

    void run()
    {
        try {
            std::unique_lock<std::mutex> lock(mutex);
            while (!stopping) {
                tick();
                wake.wait_for(lock, std::chrono::milliseconds(10), [this] { return stopping; });
            }
        } catch (...) {
            std::lock_guard<std::mutex> lock(mutex);
            if (menu.open) menu.toggle();
            OutputDebugStringW(L"GlossTrainer: input stopped\n");
        }
    }

    void render(uint32_t w, uint32_t h, shvi_overlay_sink_fn sink, void* user)
    {
        if (!w || !h || !sink) return;
        std::optional<View> view;
        uint64_t revision;
        {
            std::lock_guard<std::mutex> lock(mutex);
            if (!menu.open || !previous_game || previous_game != foreground_game()) return;
            revision = view_revision;
            if (revision != rendered_view || w != last_width || h != last_height) {
                const auto now = GetTickCount64();
                view = menu.view(frame.state == SHVI_SNAPSHOT_VALID && now - received > 2000 ? unavailable : frame);
            }
        }
        if (view) {
            if (!renderer) renderer = std::make_unique<ImGuiPanel>();
            if (!renderer->render(*view, w, h, image)) return;
            last_width = w;
            last_height = h;
            rendered_view = revision;
            ++pixel_revision;
        }
        if (image.rgba.empty() || image.width > w || image.height > h) return;
        const shvi_overlay_image panel{std::min(18u, (w - image.width) / 2), std::min(18u, (h - image.height) / 2),
            image.width, image.height, image.width * 4, pixel_revision, image.rgba.data()};
        // The first CJK atlas may take time. Drop stale pixels after focus loss or a close.
        {
            std::lock_guard<std::mutex> lock(mutex);
            if (!menu.open || !previous_game || previous_game != foreground_game()) return;
        }
        sink(user, &panel);
    }
};

int32_t start_session(const shvi_plugin_start_info* info, void** context, shvi_trainer_command_fn callback) noexcept
{
    if (!context) return 1;
    *context = nullptr;
    if (!info || info->abi_version != SHVI_PLUGIN_ABI_VERSION || info->struct_size < sizeof(*info)) return 1;
    try {
        auto state = std::make_unique<Session>(callback);
        state->input = std::thread(&Session::run, state.get());
        *context = state.release();
        return 0;
    } catch (...) { return 1; }
}
int32_t SHVI_CALL start(const shvi_plugin_start_info* info, void** context) { return start_session(info, context, nullptr); }
void SHVI_CALL update(void* context, const shvi_snapshot* snapshot)
{
    if (!context || !snapshot) return;
    auto& state = *static_cast<Session*>(context);
    auto frame = *snapshot;
    shvi::SnapshotScope scope(*snapshot);
    frame.ped = PLAYER::PLAYER_PED_ID();
    if (shvi::last_native_status() == shvi::NativeStatus::ok) {
        auto pos = ENTITY::GET_ENTITY_COORDS(frame.ped);
        frame.x = pos.x;
        frame.y = pos.y;
        frame.z = pos.z;
        if (shvi::last_native_status() != shvi::NativeStatus::ok) frame.state = SHVI_SNAPSHOT_UNAVAILABLE;
    }
    std::optional<Command> command;
    {
        std::lock_guard<std::mutex> lock(state.mutex);
        state.frame = frame;
        state.received = GetTickCount64();
        command.swap(state.pending);
    }
    if (command && state.dispatch) {
        const auto result = state.dispatch(command->id, command->value);
        std::lock_guard<std::mutex> lock(state.mutex);
        state.awaiting = false;
        if (state.menu.open) state.notify(result == 0 ? L"请求已发送至游戏队列" : L"宿主暂时无法执行此操作", GetTickCount64());
    }
}
void SHVI_CALL stop(void* context) { delete static_cast<Session*>(context); }
} // namespace
} // namespace gloss

extern "C" SHVI_PLUGIN_API int32_t SHVI_CALL shvi_plugin_get_api(uint32_t abi, shvi_plugin_api* api)
{
    if (!api || abi != SHVI_PLUGIN_ABI_VERSION) return 1;
    *api = {sizeof(*api), SHVI_PLUGIN_ABI_VERSION, gloss::start, gloss::update, gloss::stop};
    return 0;
}
extern "C" SHVI_PLUGIN_API int32_t SHVI_CALL shvi_plugin_start_with_trainer(const shvi_plugin_start_info* info,
    void** context, shvi_trainer_command_fn callback) { return gloss::start_session(info, context, callback); }
extern "C" SHVI_PLUGIN_API void SHVI_CALL shvi_plugin_render_overlay(void* context, uint32_t w, uint32_t h,
    shvi_overlay_sink_fn sink, void* user)
{
    if (context) static_cast<gloss::Session*>(context)->render(w, h, sink, user);
}
