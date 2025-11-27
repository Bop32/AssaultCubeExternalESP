#pragma once
#include <Windows.h>
#include <TlHelp32.h>

DWORD GetProcessID(const wchar_t* exeName);
HANDLE OpenGameProcess(DWORD pid);
HWND FindGameWindow(DWORD pid);
bool InitGame();
bool EnsureGameWindowHandle();
