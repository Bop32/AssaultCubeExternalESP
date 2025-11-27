#pragma once
#include <Windows.h>
#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx9.h"
#include "globals.h"

bool CreateOverlayWindow();
bool CreateDevice();
ImGuiIO& InitalizeOverlay();
void CleanUp();

// === Rendering ===
void BeginImGuiFrame(ImGuiIO& io);
void EndImGuiFrame();
//void DrawMenu(const Player& localPlayer);

// === Window + Device Logic ===
void UpdateRenderDimensions();
bool IsGameFocused();
void HandleWindowMessages(MSG& msg);
bool HandleDeviceReset(int& lastWidth, int& lastHeight);

// === WndProc ===
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);