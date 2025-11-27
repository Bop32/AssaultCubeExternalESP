#include "render.h"
#include <iostream>
#include "gameutils.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

bool CreateOverlayWindow()
{
    wc = { sizeof(WNDCLASSEX), CS_CLASSDC, WndProc, 0L, 0L,
       GetModuleHandle(NULL), nullptr, nullptr, nullptr, nullptr,
       L"OverlayClass", nullptr };

    RegisterClassEx(&wc);

    hwndOverlay = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT,
        L"OverlayClass", L"Overlay",
        WS_POPUP,
        100, 100, screenWidth, screenHeight,
        nullptr, nullptr, wc.hInstance, nullptr
    );

    SetLayeredWindowAttributes(hwndOverlay, RGB(0, 0, 0), 0, LWA_COLORKEY);

    ShowWindow(hwndOverlay, SW_SHOW);

    return true;
}

bool CreateDevice()
{
    pD3D = Direct3DCreate9(D3D_SDK_VERSION);

    if (!pD3D) return false;

    ZeroMemory(&d3dpp, sizeof(d3dpp));

    d3dpp.Windowed = TRUE;
    d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    d3dpp.hDeviceWindow = hwndOverlay;
    d3dpp.BackBufferFormat = D3DFMT_A8R8G8B8;
    d3dpp.BackBufferWidth = screenWidth;   // initial width
    d3dpp.BackBufferHeight = screenHeight;  // initial height
    d3dpp.BackBufferCount = 1;
    d3dpp.EnableAutoDepthStencil = TRUE;
    d3dpp.AutoDepthStencilFormat = D3DFMT_D16;
    d3dpp.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;

    return SUCCEEDED(pD3D->CreateDevice(
        D3DADAPTER_DEFAULT,
        D3DDEVTYPE_HAL,
        hwndOverlay,
        D3DCREATE_SOFTWARE_VERTEXPROCESSING,
        &d3dpp,
        &pDevice
    ));
}

ImGuiIO& InitalizeOverlay()
{
    CreateOverlayWindow();
    CreateDevice();

    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    ImGui::StyleColorsDark();

    ImGui_ImplWin32_Init(hwndOverlay);
    ImGui_ImplDX9_Init(pDevice);

    return io;
}

void HandleWindowMessages(MSG& msg)
{
    if (PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

void UpdateRenderDimensions()
{
    RECT clientRect;
    
    if (!GetClientRect(hwndGame, &clientRect)) return;

    int width = clientRect.right - clientRect.left;
    int height = clientRect.bottom - clientRect.top;

    if (width <= 0 || height <= 0) return;

    POINT topLeft = { 0, 0 };
    ClientToScreen(hwndGame, &topLeft);

    screenWidth = width;
    screenHeight = height;

    MoveWindow(hwndOverlay, topLeft.x, topLeft.y, screenWidth, screenHeight, TRUE);
}

bool HandleDeviceReset(int& lastWidth, int& lastHeight)
{
    if (screenWidth == lastWidth && screenHeight == lastHeight) return true;

    if (screenWidth <= 0 || screenHeight <= 0)
    {
        std::cerr << "[ERROR] Screen widith or screen height is 0 " << "Width: " << screenWidth << " Height:" << screenHeight << std::endl;
        return false; 
    }

    lastWidth = screenWidth;
    lastHeight = screenHeight;

    // Tell ImGui to release device objects
    ImGui_ImplDX9_InvalidateDeviceObjects();


    // Update backbuffer size
    d3dpp.BackBufferWidth = screenWidth;
    d3dpp.BackBufferHeight = screenHeight;

    // Reset device
    HRESULT hr = pDevice->Reset(&d3dpp);

    if (FAILED(hr))
    {
        std::cerr << "[ERROR] Device reset failed: " << std::hex << hr << std::endl;
        return false;
    }

    // Recreate ImGui objects
    ImGui_ImplDX9_CreateDeviceObjects();
    SetWindowPos(hwndOverlay, HWND_TOPMOST, 0, 0, lastWidth, lastHeight, SWP_NOZORDER | SWP_SHOWWINDOW);

    return true;
}

void BeginImGuiFrame(ImGuiIO& io)
{
    ImGui_ImplDX9_NewFrame();
    ImGui_ImplWin32_NewFrame();
    io.MouseDown[0] = ( GetAsyncKeyState(VK_LBUTTON) & 0x8000 ) != 0;
    ImGui::NewFrame();
}

void EndImGuiFrame()
{
    ImGui::BuildPlayerList();
    pDevice->Clear(0, NULL, D3DCLEAR_TARGET, D3DCOLOR_ARGB(0, 0, 0, 0), 1.0f, 0);

    if (pDevice->BeginScene() >= 0)
    {
        ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
        pDevice->EndScene();
    }
    pDevice->Present(NULL, NULL, NULL, NULL);
}

bool IsGameFocused()
{
    RECT rect;

    if (!GetClientRect(hwndGame, &rect)) return false;

    int width = rect.right - rect.left;
    int height = rect.bottom - rect.top;

    if (width <= 0 || height <= 0) return false;

    HWND fg = GetForegroundWindow();

    if (!fg) return false; // lost focus / tabbed out

    return fg == hwndGame;
}

void CleanUp()
{
    ImGui_ImplDX9_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    if (pDevice) pDevice->Release();
    if (pD3D) pD3D->Release();

    UnregisterClass(wc.lpszClassName, wc.hInstance);
}

LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))  return true;

    switch (msg)
    {
        case WM_SIZE:
            if (wParam == SIZE_MINIMIZED) return 0;
            screenWidth = (UINT) LOWORD(lParam);
            screenHeight = (UINT) HIWORD(lParam);
            return 0;

        case WM_SYSCOMMAND:
            if (( wParam & 0xfff0 ) == SC_KEYMENU)
                return 0;
            break;

        case WM_DESTROY:
            ::PostQuitMessage(0);
            return 0;
    }

    return ::DefWindowProcW(hWnd, msg, wParam, lParam);
}
