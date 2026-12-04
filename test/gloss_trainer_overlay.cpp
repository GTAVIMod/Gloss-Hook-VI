#include <windows.h>
#include <array>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <vector>

namespace input_fixture {
HWND game = nullptr;
HWND foreground = nullptr;
std::array<bool, 256> keys{};
HWND WINAPI get_foreground() { return foreground; }
SHORT WINAPI key_state(int key) { return keys.at(key) ? static_cast<SHORT>(-32768) : 0; }
}
#define GetForegroundWindow input_fixture::get_foreground
#define GetAsyncKeyState input_fixture::key_state
#include "../plugins/GlossTrainer/plugin.cpp"
#undef GetAsyncKeyState
#undef GetForegroundWindow

namespace {
struct Capture {
    int calls = 0;
    shvi_overlay_image descriptor{};
    std::vector<uint8_t> pixels;
    static void SHVI_CALL receive(void* user, const shvi_overlay_image* image)
    {
        auto& c = *static_cast<Capture*>(user);
        ++c.calls;
        c.descriptor = *image;
        c.descriptor.rgba = nullptr;
        c.pixels.assign(image->rgba, image->rgba + size_t(image->stride) * image->height);
    }
    void save(const std::filesystem::path& path) const
    {
        std::ofstream out(path, std::ios::binary);
        out << "P6\n" << descriptor.width << ' ' << descriptor.height << "\n255\n";
        for (size_t i = 0; i + 3 < pixels.size(); i += 4) out.write(reinterpret_cast<const char*>(pixels.data()+i), 3);
        if (!out) throw std::runtime_error("could not write test image");
    }
};
int failed = 0;
void check(bool ok, const char* label) { std::printf("%s %s\n", ok ? "PASS" : "FAIL", label); if (!ok) ++failed; }
void tap(gloss::Session& session, int key)
{
    input_fixture::keys[key] = true;
    session.tick();
    input_fixture::keys[key] = false;
    session.tick();
}
Capture capture(gloss::Session& session, uint32_t w = 1920, uint32_t h = 1080)
{
    Capture result;
    shvi_plugin_render_overlay(&session, w, h, Capture::receive, &result);
    return result;
}
}
int main(int argc, char** argv)
{
    // A message-only HWND gives the production focus check a real class and PID without taking focus.
    WNDCLASSW wc{};
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpfnWndProc = DefWindowProcW;
    wc.lpszClassName = L"sgaWindowClass";
    if (!RegisterClassW(&wc)) return 2;
    using namespace input_fixture;
    game = CreateWindowExW(0, wc.lpszClassName, L"fixture", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, wc.hInstance, nullptr);
    if (!game) return 3;
    int32_t (SHVI_CALL *commands)(uint32_t, int32_t) = [](uint32_t, int32_t) -> int32_t { return 0; };
    gloss::Session session(commands);
    foreground = game;
    session.tick();
    check(capture(session).calls == 0, "closed menu supplies no image");
    tap(session, VK_F5);
    const auto home = capture(session);
    check(home.calls == 1 && home.pixels.size() >= 1024, "F5 submits a real RGBA panel");
    if (home.calls != 1 || home.pixels.empty()) return 4;
    bool opaque = true, contrast = false;
    for (size_t i=0; i<home.pixels.size(); i+=4) {
        opaque = opaque && home.pixels[i+3] == 255;
        contrast = contrast || home.pixels[i] > 200;
    }
    check(opaque && contrast, "opaque panel includes bright foreground detail");
    auto same = capture(session);
    check(same.pixels == home.pixels && same.descriptor.revision == home.descriptor.revision, "unchanged frame reuses revision and pixels");
    tap(session, VK_DOWN);
    const auto second = capture(session);
    check(second.pixels != home.pixels && second.descriptor.revision != home.descriptor.revision, "navigation changes ImGui pixels");
    tap(session, VK_RETURN);
    const auto vehicles = capture(session);
    check(vehicles.pixels != second.pixels, "submenu produces distinct pixels");
    const auto small = capture(session, 320, 240);
    check(small.calls == 1 && small.descriptor.x + small.descriptor.width <= 320 && small.descriptor.y + small.descriptor.height <= 240, "resized panel fits viewport");
    tap(session, VK_F5);
    check(capture(session).calls == 0, "second F5 hides menu");
    tap(session, VK_F5);
    foreground = nullptr;
    check(capture(session).calls == 0, "focus loss blocks next presentation immediately");
    session.tick();
    foreground = game;
    session.tick();
    check(capture(session).calls == 0, "returning from another app keeps menu closed");
    tap(session, VK_F5);
    tap(session, VK_F4);
    check(capture(session).calls == 0, "F4 returns control to the host menu");
    if (argc == 2) {
        const auto dir = std::filesystem::path(argv[1]);
        std::filesystem::create_directories(dir);
        home.save(dir / "home.ppm"); second.save(dir / "second.ppm"); vehicles.save(dir / "vehicles.ppm");
    }
    DestroyWindow(game);
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    return failed == 0 ? 0 : 1;
}
