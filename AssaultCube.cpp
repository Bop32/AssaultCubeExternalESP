#include <iostream>
#include "gameutils.h"
#include <imgui.h>
#include "render.h"
#include "Player.h"
#include "Cheat.h"
#include <vector>
#include <string.h>
#include "memory.h"

using namespace std;

int waitCount = 0;


int main()
{

    if (!InitGame())
    {
        std::cerr << "Could not init game." << std::endl;
        return -1;
    }

    UpdateRenderDimensions();
    ImGuiIO& io = InitalizeOverlay();

    while (msg.message != WM_QUIT)
    {
        if (!hGame || WaitForSingleObject(hGame, 0) != WAIT_TIMEOUT)
        {
            cerr << "[!] Could not find the process anymore, quitting... " << hGame << endl;
            break;
        }

        HandleWindowMessages(msg);
        UpdateRenderDimensions();

        if (!HandleDeviceReset(lastWidth, lastHeight)) break;

        io.DisplaySize = ImVec2((float) screenWidth, (float) screenHeight);

        if (!EnsureGameWindowHandle() || !IsGameFocused())
        {
            ShowWindow(hwndOverlay, SW_HIDE);
            continue;
        }
        else
        {
            ShowWindow(hwndOverlay, SW_SHOW);
        }

        GetViewMatrix();

        LocalPlayer = GetLocalPlayer();

        vector<Player> players = BuildPlayerList(LocalPlayer);

        vector<Entity> entities = BuildEntityList();

        BeginImGuiFrame(io);

        DrawEsp(players, entities);

        EndImGuiFrame();
    }

    CleanUp();
    return 0;
}
