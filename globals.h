#pragma once
#include <d3d9.h>
#include "structs.h"
#include "Player.h"
#include <vector>

class Player;

extern HWND hwndOverlay;
extern HWND hwndGame;
extern LPDIRECT3D9 pD3D;
extern LPDIRECT3DDEVICE9 pDevice;
extern HANDLE hGame;
extern MSG msg;
extern WNDCLASSEX wc;
extern D3DPRESENT_PARAMETERS d3dpp;

constexpr uintptr_t OFFSET_LOCALPLAYER = 0x0058AC00;
constexpr uintptr_t OFFSET_NUMPLAYERS = 0x0058AC0C;
constexpr uintptr_t OFFSET_PLAYERLIST = 0x0058AC04;
constexpr uintptr_t OFFSET_VIEWMATRIX_BASE = 0x0057DFD0;

constexpr uintptr_t OFFSET_ENTITIES = 0x0059086C;       //.text:004BF240 8B 1D 6C 08 59 00
constexpr uintptr_t OFFSET_ENTITIES_COUNT = 0x00590874; //.text:004BF214 3B 35 74 08 59 00

extern int screenWidth;
extern int screenHeight;
extern float* matrix;
extern int lastWidth;
extern int lastHeight;

extern Player LocalPlayer;
extern std::vector<Player> PlayerList;

bool WorldToScreen(const Vector3& world, Vector2& screen, float* m, int width, int height);

inline const wchar_t* assault_cube_procname = L"ac_client.exe";