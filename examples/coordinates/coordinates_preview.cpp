#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <wrl/client.h>

#include "imgui.h"
#include "backends/imgui_impl_dx11.h"
#include "backends/imgui_impl_win32.h"
#include "shvi/asi_loader.h"
#include "shvi/game_native.h"
#include "shvi/hud.h"
#include "shvi/imgui_hud.hpp"
#include "shvi/native_call.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <filesystem>

// The Win32 backend leaves the declaration to the application.
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

namespace
{
    using Microsoft::WRL::ComPtr;
    using Clock = std::chrono::steady_clock;

    constexpr wchar_t kWindowClass[] = L"ShviCoordinatesPreview";
    constexpr wchar_t kWindowTitle[] = L"Script Hook VI | Simulated coordinates preview | T switches theme";
    constexpr uint64_t kBuildKey = UINT64_C(1794606036); // SDK catalog, see natives.h.
    constexpr uint64_t kPlayerPedId = UINT64_C(0x6471F11FF69D8A77);
    constexpr uint64_t kDoesEntityExist = UINT64_C(0xD1F0E9882BD42914);
    constexpr uint64_t kGetEntityCoords = UINT64_C(0x6C660BB25792A0F9);
    constexpr uint64_t kSamplePed[] = {1, 2};

    shvi_status SHVI_CALL dispatch_host(void*, uint64_t operation, const uint64_t* arguments,
                                       uint32_t count, uint64_t*)
    {
        if (operation == SHVI_OP_HUD_BOTTOM_RIGHT_TEXT)
            return shvi::draw_imgui_hud_text(arguments, count);
        return SHVI_NOT_FOUND;
    }

    struct SmokeProbe
    {
        uint32_t successful_hud_requests = 0;
        uint32_t failed_hud_requests = 0;
    };

    shvi_status SHVI_CALL dispatch_smoke(void* user_data, uint64_t operation, const uint64_t* arguments,
                                        uint32_t count, uint64_t* result)
    {
        const auto status = dispatch_host(nullptr, operation, arguments, count, result);
        if (operation == SHVI_OP_HUD_BOTTOM_RIGHT_TEXT)
        {
            auto& probe = *static_cast<SmokeProbe*>(user_data);
            if (status == SHVI_OK)
                ++probe.successful_hud_requests;
            else
                ++probe.failed_hud_requests;
        }
        return status;
    }

    shvi_status SHVI_CALL dispatch_game_native(void* user_data, uint64_t hash, const uint64_t* args,
                                              uint32_t argc, uint64_t* results, uint32_t retc) noexcept
    {
        switch (hash)
        {
        case kPlayerPedId:
            if (argc != 0 || retc != 2)
                return SHVI_INVALID_ARGUMENT;
            results[0] = kSamplePed[0];
            results[1] = kSamplePed[1];
            return SHVI_OK;
        case kDoesEntityExist:
            if (argc != 2 || retc != 1)
                return SHVI_INVALID_ARGUMENT;
            results[0] = args[0] == kSamplePed[0] && args[1] == kSamplePed[1];
            return SHVI_OK;
        case kGetEntityCoords:
        {
            // The sample ped is always alive. The third input cell is the BOOL alive flag.
            if (argc != 3 || retc != 2 || args[2] > 1)
                return SHVI_INVALID_ARGUMENT;
            if (args[0] != kSamplePed[0] || args[1] != kSamplePed[1])
                return SHVI_NOT_FOUND;
            const auto started = *static_cast<const Clock::time_point*>(user_data);
            const double seconds = std::chrono::duration<double>(Clock::now() - started).count();
            const shvi::natives::Vector3 simulated_position{
                static_cast<float>(120.0 + 38.0 * std::cos(seconds * 0.65)),
                static_cast<float>(-75.0 + 28.0 * std::sin(seconds * 0.65)),
                static_cast<float>(14.0 + 3.5 * std::sin(seconds * 1.1)),
            };
            shvi::native_detail::pack(results, simulated_position);
            return SHVI_OK;
        }
        default:
            return SHVI_NOT_FOUND;
        }
    }

    LRESULT WINAPI window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam)
    {
        if (ImGui_ImplWin32_WndProcHandler(window, message, wparam, lparam))
            return 1;
        if (message == WM_CLOSE)
        {
            PostQuitMessage(0);
            return 0;
        }
        return DefWindowProcW(window, message, wparam, lparam);
    }

    bool check_status(const char* operation, shvi_status status)
    {
        if (status == SHVI_OK)
            return true;
        std::fprintf(stderr, "%s failed (%d). See asi.log beside the preview executable for loader events.\n",
                     operation, static_cast<int>(status));
        return false;
    }

    bool check_dx(const char* operation, HRESULT status)
    {
        if (SUCCEEDED(status))
            return true;
        std::fprintf(stderr, "%s failed (0x%08lX).\n", operation, static_cast<unsigned long>(status));
        return false;
    }

    struct Preview
    {
        HINSTANCE instance = GetModuleHandleW(nullptr);
        ATOM window_class = 0;
        HWND window = nullptr;
        ComPtr<ID3D11Device> device;
        ComPtr<ID3D11DeviceContext> immediate;
        ComPtr<IDXGISwapChain> swap_chain;
        ComPtr<ID3D11RenderTargetView> render_target;
        UINT width = 0;
        UINT height = 0;
        ImGuiContext* imgui = nullptr;
        bool win32_ready = false;
        bool dx11_ready = false;

        ~Preview()
        {
            if (dx11_ready)
                ImGui_ImplDX11_Shutdown();
            if (win32_ready)
                ImGui_ImplWin32_Shutdown();
            if (imgui)
                ImGui::DestroyContext(imgui);
            if (immediate)
                immediate->ClearState();
            render_target.Reset();
            swap_chain.Reset();
            if (window)
                DestroyWindow(window);
            if (window_class)
                UnregisterClassW(kWindowClass, instance);
        }

        bool initialize(bool smoke)
        {
            ImGui_ImplWin32_EnableDpiAwareness();
            WNDCLASSW window_definition{};
            window_definition.lpfnWndProc = window_proc;
            window_definition.hInstance = instance;
            window_definition.lpszClassName = kWindowClass;
            window_class = RegisterClassW(&window_definition);
            if (window_class)
                window = CreateWindowExW(0, kWindowClass, kWindowTitle, WS_OVERLAPPEDWINDOW,
                                         CW_USEDEFAULT, CW_USEDEFAULT, 1024, 640,
                                         nullptr, nullptr, instance, nullptr);
            if (!window)
            {
                std::fprintf(stderr, "Could not create the preview window (%lu).\n", GetLastError());
                return false;
            }

            DXGI_SWAP_CHAIN_DESC layout{};
            layout.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
            layout.SampleDesc.Count = 1;
            layout.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
            layout.BufferCount = 2;
            layout.OutputWindow = window;
            layout.Windowed = TRUE;
            layout.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
            const auto create_device = [&](D3D_DRIVER_TYPE driver) {
                return D3D11CreateDeviceAndSwapChain(
                    nullptr, driver, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &layout,
                    swap_chain.ReleaseAndGetAddressOf(), device.ReleaseAndGetAddressOf(),
                    nullptr, immediate.ReleaseAndGetAddressOf());
            };
            HRESULT status = smoke ? create_device(D3D_DRIVER_TYPE_WARP) : create_device(D3D_DRIVER_TYPE_HARDWARE);
            if (!smoke && FAILED(status))
                status = create_device(D3D_DRIVER_TYPE_WARP);
            if (!check_dx("D3D11CreateDeviceAndSwapChain", status))
                return false;

            IMGUI_CHECKVERSION();
            imgui = ImGui::CreateContext();
            auto& io = ImGui::GetIO();
            io.IniFilename = nullptr;
            // A higher-resolution atlas keeps the coordinate digits sharp on larger displays.
            wchar_t windows_dir[MAX_PATH];
            const auto dir_length = GetWindowsDirectoryW(windows_dir, MAX_PATH);
            if (dir_length && dir_length < MAX_PATH)
            {
                const auto font = std::filesystem::path(windows_dir) / L"Fonts" / L"consola.ttf";
                std::error_code error;
                if (std::filesystem::is_regular_file(font, error) &&
                    io.Fonts->AddFontFromFileTTF(font.u8string().c_str(), 24.0f))
                    io.FontGlobalScale = 16.0f / 24.0f;
            }
            ImGui::StyleColorsDark();
            win32_ready = ImGui_ImplWin32_Init(window);
            dx11_ready = win32_ready && ImGui_ImplDX11_Init(device.Get(), immediate.Get());
            if (!dx11_ready || !ImGui_ImplDX11_CreateDeviceObjects() || !ImGui::GetIO().Fonts->TexID)
            {
                std::fprintf(stderr, "Could not initialize Dear ImGui Win32/DX11 backends.\n");
                return false;
            }

            if (!smoke)
                ShowWindow(window, SW_SHOWNORMAL);
            return true;
        }

        bool resize(UINT new_width, UINT new_height)
        {
            if (new_width == width && new_height == height)
                return true;
            immediate->OMSetRenderTargets(0, nullptr, nullptr);
            render_target.Reset();
            if (!check_dx("ResizeBuffers", swap_chain->ResizeBuffers(0, new_width, new_height, DXGI_FORMAT_UNKNOWN, 0)))
                return false;
            ComPtr<ID3D11Texture2D> buffer;
            if (!check_dx("GetBuffer", swap_chain->GetBuffer(0, IID_PPV_ARGS(buffer.GetAddressOf()))) ||
                !check_dx("CreateRenderTargetView", device->CreateRenderTargetView(buffer.Get(), nullptr,
                                                                                  render_target.GetAddressOf())))
                return false;
            width = new_width;
            height = new_height;
            return true;
        }

        bool verify_rendered_pixels(const float* clear_color, bool expect_hud)
        {
            ComPtr<ID3D11Texture2D> back_buffer;
            if (!check_dx("GetBuffer for smoke readback", swap_chain->GetBuffer(0, IID_PPV_ARGS(back_buffer.GetAddressOf()))))
                return false;
            D3D11_TEXTURE2D_DESC layout{};
            back_buffer->GetDesc(&layout);
            layout.Usage = D3D11_USAGE_STAGING;
            layout.BindFlags = 0;
            layout.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
            layout.MiscFlags = 0;
            ComPtr<ID3D11Texture2D> readback;
            if (!check_dx("CreateTexture2D for smoke readback", device->CreateTexture2D(&layout, nullptr, readback.GetAddressOf())))
                return false;
            immediate->CopyResource(readback.Get(), back_buffer.Get());
            D3D11_MAPPED_SUBRESOURCE mapped{};
            if (!check_dx("Map smoke readback", immediate->Map(readback.Get(), 0, D3D11_MAP_READ, 0, &mapped)))
                return false;

            unsigned char background[4];
            for (std::size_t channel = 0; channel < sizeof(background); ++channel)
                background[channel] = static_cast<unsigned char>(std::lround(clear_color[channel] * 255.0f));
            UINT left = layout.Width, top = layout.Height, right = 0, bottom = 0;
            for (UINT y = 0; y < layout.Height; ++y)
            {
                const auto* row = static_cast<const unsigned char*>(mapped.pData) + static_cast<std::size_t>(y) * mapped.RowPitch;
                for (UINT x = 0; x < layout.Width; ++x)
                {
                    if (std::memcmp(row + static_cast<std::size_t>(x) * sizeof(background), background, sizeof(background)) == 0)
                        continue;
                    left = (std::min)(left, x);
                    top = (std::min)(top, y);
                    right = (std::max)(right, x);
                    bottom = y;
                }
            }
            immediate->Unmap(readback.Get(), 0);

            const bool has_pixels = left < layout.Width;
            if (!expect_hud && !has_pixels)
                return true;
            // Check the full painted bounds and both edge gaps at the default window size.
            const UINT right_gap = layout.Width - 1 - right;
            const UINT bottom_gap = layout.Height - 1 - bottom;
            if (expect_hud && has_pixels && left >= layout.Width / 2 && top >= layout.Height / 2 &&
                right_gap > 0 && right_gap <= layout.Width / 20 &&
                bottom_gap > 0 && bottom_gap <= layout.Height / 20)
                return true;
            std::fprintf(stderr, "Unexpected smoke pixels (%s HUD, bounds %u,%u to %u,%u in %ux%u).\n",
                         expect_hud ? "expected bottom-right" : "expected no",
                         left, top, right, bottom, layout.Width, layout.Height);
            return false;
        }

        bool run(shvi_context* context, SmokeProbe* smoke)
        {
            bool light = false;
            bool occluded = false;
            bool plugin_loaded = true;
            int smoke_vertices = 0;
            int smoke_indices = 0;
            for (;;)
            {
                MSG message{};
                while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE))
                {
                    if (message.message == WM_QUIT)
                        return !smoke && message.wParam == 0;
                    TranslateMessage(&message);
                    DispatchMessageW(&message);
                }
                if (IsIconic(window))
                {
                    if (smoke)
                        return false;
                    WaitMessage();
                    continue;
                }
                if (occluded)
                {
                    const HRESULT status = swap_chain->Present(0, DXGI_PRESENT_TEST);
                    if (!check_dx("Present test", status))
                        return false;
                    if (status == DXGI_STATUS_OCCLUDED)
                    {
                        Sleep(50);
                        continue;
                    }
                }

                ImGui_ImplWin32_NewFrame();
                const ImVec2 size = ImGui::GetIO().DisplaySize;
                if (size.x <= 0 || size.y <= 0)
                {
                    if (smoke)
                    {
                        std::fprintf(stderr, "The smoke-test window has no drawable area.\n");
                        return false;
                    }
                    WaitMessage();
                    continue;
                }
                if (!resize(static_cast<UINT>(size.x), static_cast<UINT>(size.y)))
                    return false;
                ImGui_ImplDX11_NewFrame();
                ImGui::NewFrame();
                if (ImGui::IsKeyPressed(ImGuiKey_T, false))
                {
                    light = !light;
                    if (light)
                        ImGui::StyleColorsLight();
                    else
                        ImGui::StyleColorsDark();
                }
                if (smoke)
                    *smoke = {};
                const auto tick_status = shvi_context_tick(context);
                ImGui::Render();
                if (!check_status("shvi_context_tick", tick_status))
                    return false;

                const float dark_clear[] = {0.075f, 0.090f, 0.115f, 1.0f};
                const float light_clear[] = {0.89f, 0.91f, 0.93f, 1.0f};
                const float* clear_color = light ? light_clear : dark_clear;
                immediate->OMSetRenderTargets(1, render_target.GetAddressOf(), nullptr);
                immediate->ClearRenderTargetView(render_target.Get(), clear_color);
                ImDrawData* draw_data = ImGui::GetDrawData();
                ImGui_ImplDX11_RenderDrawData(draw_data);
                if (smoke)
                {
                    const uint32_t expected_requests = plugin_loaded ? 1u : 0u;
                    const bool valid_geometry = plugin_loaded
                        ? draw_data->TotalVtxCount > 0 && draw_data->TotalIdxCount > 0
                        : draw_data->TotalVtxCount == 0 && draw_data->TotalIdxCount == 0;
                    if (smoke->successful_hud_requests != expected_requests || smoke->failed_hud_requests != 0 ||
                        !draw_data->Valid || !valid_geometry)
                    {
                        std::fprintf(stderr, "Unexpected HUD draw data (%u successful requests, %u failed, %d vertices, %d indices).\n",
                                     smoke->successful_hud_requests, smoke->failed_hud_requests,
                                     draw_data->TotalVtxCount, draw_data->TotalIdxCount);
                        return false;
                    }
                    if (!verify_rendered_pixels(clear_color, plugin_loaded))
                        return false;
                }
                const HRESULT status = swap_chain->Present(smoke ? 0 : 1, 0);
                if (!check_dx("Present", status))
                    return false;
                occluded = !smoke && status == DXGI_STATUS_OCCLUDED;

                if (smoke)
                {
                    if (!plugin_loaded)
                    {
                        std::printf("Coordinates preview smoke test passed (%d vertices, %d indices, bottom-right pixels on D3D11 WARP, clear after ASI unload).\n",
                                    smoke_vertices, smoke_indices);
                        return true;
                    }
                    smoke_vertices = draw_data->TotalVtxCount;
                    smoke_indices = draw_data->TotalIdxCount;
                    if (!check_status("shvi_asi_close", shvi_asi_close(context)))
                        return false;
                    plugin_loaded = false;
                }
            }
        }
    };
}

int main(int argc, char** argv)
{
    const bool smoke = argc == 2 && std::strcmp(argv[1], "--smoke") == 0;
    if (argc != 1 && !smoke)
    {
        std::fprintf(stderr, "Usage: shvi_coordinates_preview [--smoke]\n");
        return 1;
    }

    wchar_t executable[32768];
    const DWORD length = GetModuleFileNameW(nullptr, executable, 32768);
    if (!length || length == 32768)
    {
        std::fprintf(stderr, "Could not resolve the preview executable directory (%lu).\n", GetLastError());
        return 1;
    }
    const auto directory = std::filesystem::path(executable).parent_path();

    Preview preview;
    if (!preview.initialize(smoke))
        return 1;

    auto started = Clock::now();
    SmokeProbe probe;
    const shvi_host_api host{sizeof(shvi_host_api), SHVI_ABI_VERSION,
                             smoke ? dispatch_smoke : dispatch_host, smoke ? &probe : nullptr};
    const shvi_game_native_api natives{
        sizeof(shvi_game_native_api), SHVI_GAME_NATIVE_ABI_VERSION, kBuildKey, dispatch_game_native, &started};
    shvi_context* context = nullptr;
    if (!check_status("shvi_context_create_with_natives", shvi_context_create_with_natives(&host, &natives, &context)))
        return 1;

    const bool ran = check_status("shvi_asi_open", shvi_asi_open(context, directory.c_str())) &&
                     check_status("shvi_asi_load", shvi_asi_load(context, L"shvi_coordinates.asi", nullptr, nullptr)) &&
                     preview.run(context, smoke ? &probe : nullptr);
    const bool closed = check_status("shvi_context_destroy", shvi_context_destroy(context));
    return ran && closed ? 0 : 1;
}
