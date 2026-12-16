#include "hooks.hpp"
#include "menu.h"

#include <Windows.h>
#include <d3d11.h>
#include <wrl/client.h>

#include <atomic>
#include <mutex>

#include <imgui.h>
#include <imgui_impl_dx11.h>
#include <imgui_impl_win32.h>
#include <notifications.h>
#include <safetyhook.hpp>
#include "scimitar.h"
#include "features.h"

#include "gadget_textures.h"
#include "operator_textures.h"

#include "Engine.h"

#pragma comment(lib, "d3d11.lib")

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

using Microsoft::WRL::ComPtr;

inline bool bStartedCommands = false;

namespace
{
    constexpr std::size_t present_index = 8;
    constexpr std::size_t resize_buffers_index = 13;

    safetyhook::InlineHook present_hook;
    safetyhook::InlineHook resize_buffers_hook;

    std::atomic_int active_calls = 0;
    std::recursive_mutex imgui_mutex;

    bool initialized = false;
    IDXGISwapChain* target_swap_chain = nullptr;
    HWND window = nullptr;
    WNDPROC original_wndproc = nullptr;

    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<ID3D11RenderTargetView> render_target;

    struct CallGuard
    {
        CallGuard()
        {
            ++active_calls;
        }
        ~CallGuard()
        {
            --active_calls;
        }
    };

    bool menu_wants_input(UINT msg)
    {
        const ImGuiIO& io = ImGui::GetIO();

        if (msg >= WM_MOUSEFIRST && msg <= WM_MOUSELAST) return io.WantCaptureMouse;

        if (msg >= WM_KEYFIRST && msg <= WM_KEYLAST) return io.WantCaptureKeyboard;

        return false;
    }

    LRESULT CALLBACK wndproc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
    {
        CallGuard guard;

        {
            std::scoped_lock lock(imgui_mutex);

            if (ImGui::GetCurrentContext())
            {
                ImGui_ImplWin32_WndProcHandler(hwnd, msg, wparam, lparam);

                if (menu::open && msg == WM_SETCURSOR && LOWORD(lparam) == HTCLIENT)
                {
                    SetCursor(nullptr);
                    return TRUE;
                }

                if (menu::open && menu_wants_input(msg))
                    return TRUE;
            }
        }

        return CallWindowProcW(original_wndproc, hwnd, msg, wparam, lparam);
    }

    bool initialize(IDXGISwapChain* swap_chain)
    {
        ComPtr<ID3D11Device> swap_chain_device;
        if (FAILED(swap_chain->GetDevice(IID_PPV_ARGS(&swap_chain_device))))
            return false;

        DXGI_SWAP_CHAIN_DESC desc{};
        if (FAILED(swap_chain->GetDesc(&desc)) || !IsWindow(desc.OutputWindow))
            return false;

        device = swap_chain_device;
        device->GetImmediateContext(&context);
        window = desc.OutputWindow;

        ImGui::CreateContext();

        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = nullptr;
        io.LogFilename = nullptr;
        io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
        io.ConfigErrorRecovery = true;
        io.ConfigErrorRecoveryEnableAssert = false;
        io.ConfigErrorRecoveryEnableTooltip = true;

        menu::initialize();

        const bool win32_ready = ImGui_ImplWin32_Init(window);

        if (!win32_ready || !ImGui_ImplDX11_Init(device.Get(), context.Get()))
        {
            if (win32_ready) ImGui_ImplWin32_Shutdown();

            ImGui::DestroyContext();
            context.Reset();
            device.Reset();
            return false;
        }

        rendering::initialize_gadget_icons(device.Get());
        rendering::initialize_operator_icons(device.Get());

        target_swap_chain = swap_chain;
        initialized = true;

        original_wndproc = reinterpret_cast<WNDPROC>(SetWindowLongPtrW(window, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(wndproc)));

        return true;
    }

    void create_render_target(IDXGISwapChain* swap_chain)
    {
        ComPtr<ID3D11Texture2D> back_buffer;
        if (SUCCEEDED(swap_chain->GetBuffer(0, IID_PPV_ARGS(&back_buffer))))
            device->CreateRenderTargetView(back_buffer.Get(), nullptr, &render_target);
    }

    void render_frame(IDXGISwapChain* swap_chain)
    {
        std::scoped_lock lock(imgui_mutex);

        if (!initialized && !initialize(swap_chain))
            return;

        if (swap_chain != target_swap_chain)
            return;

        if (!render_target)
            create_render_target(swap_chain);

        if (!render_target)
            return;

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();

        const ImVec2 display_size = ImGui::GetIO().DisplaySize;
        if (display_size.x <= 0.0f || display_size.y <= 0.0f)
            return;

        ImGui::NewFrame();
        menu::render();


        if (scimitar::RoundManager::isInRound())
        {
            puru::ragebot();
            puru::visuals();
            puru::dev();
            puru::vault_tp();
            puru::rappel_fly();
            puru::third_person();
            puru::display_options();
            puru::fov();
            puru::aspect_ratio();
            puru::ghosting();
        }
        

        RauchUi::Notify::Render();

        ImGui::Render();
        context->OMSetRenderTargets(1, render_target.GetAddressOf(), nullptr);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    }

    HRESULT WINAPI present(IDXGISwapChain* swap_chain, UINT sync_interval, UINT flags)
    {
        CallGuard guard;

        if (!(flags & DXGI_PRESENT_TEST)) 
            render_frame(swap_chain);

        return present_hook.stdcall<HRESULT>(swap_chain, sync_interval, flags);
    }

    HRESULT WINAPI resize_buffers(IDXGISwapChain* swap_chain, UINT buffer_count, UINT width, UINT height, DXGI_FORMAT format, UINT flags)
    {
        CallGuard guard;

        {
            std::scoped_lock lock(imgui_mutex);

            if (swap_chain == target_swap_chain)
                render_target.Reset();
        }

        return resize_buffers_hook.stdcall<HRESULT>(swap_chain, buffer_count, width, height, format, flags);
    }
}

bool hooks::install()
{
    HWND dummy_window = CreateWindowExW(0, L"STATIC", L"", WS_OVERLAPPEDWINDOW, 0, 0, 100, 100, nullptr, nullptr, nullptr, nullptr);
    if (!dummy_window)
        return false;

    DXGI_SWAP_CHAIN_DESC desc{};
    desc.BufferCount = 1;
    desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.OutputWindow = dummy_window;
    desc.SampleDesc.Count = 1;
    desc.Windowed = TRUE;
    desc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    ComPtr<IDXGISwapChain> swap_chain;
    ComPtr<ID3D11Device> dummy_device;
    ComPtr<ID3D11DeviceContext> dummy_context;

    const HRESULT result = D3D11CreateDeviceAndSwapChain(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION,
        &desc, &swap_chain, &dummy_device, nullptr, &dummy_context);

    if (FAILED(result))
    {
        DestroyWindow(dummy_window);
        return false;
    }

    void** vtable = *reinterpret_cast<void***>(swap_chain.Get());
    void* present_target = vtable[ present_index ];
    void* resize_buffers_target = vtable[ resize_buffers_index ];

    swap_chain.Reset();
    dummy_context.Reset();
    dummy_device.Reset();
    DestroyWindow(dummy_window);

    present_hook = safetyhook::create_inline(present_target, present);
    resize_buffers_hook = safetyhook::create_inline(resize_buffers_target, resize_buffers);

    return present_hook && resize_buffers_hook;
}

void hooks::uninstall()
{
    (void)present_hook.disable();
    (void)resize_buffers_hook.disable();

    if (original_wndproc)
        SetWindowLongPtrW(window, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(original_wndproc));

    while (active_calls > 0)
        Sleep(10);

    present_hook = {};
    resize_buffers_hook = {};

    std::scoped_lock lock(imgui_mutex);

    if (initialized)
    {
        rendering::shutdown_gadget_icons();
        rendering::shutdown_operator_icons();

        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
        initialized = false;
    }

    target_swap_chain = nullptr;
    render_target.Reset();
    context.Reset();
    device.Reset();
}
