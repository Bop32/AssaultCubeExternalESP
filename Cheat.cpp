#include "structs.h"
#include "Player.h"
#include "globals.h"
#include "memory.h"
#include <vector>
#include "Cheat.h"

using namespace std;

bool WorldToScreen(const Vector3& world, Vector2& screen, float* m, int width, int height)
{
    float w = world.x * m[3] + world.y * m[7] + world.z * m[11] + m[15];

    if (w < 0.001f) return false;

    float x = world.x * m[0] + world.y * m[4] + world.z * m[8] + m[12];
    float y = world.x * m[1] + world.y * m[5] + world.z * m[9] + m[13];

    x /= w;
    y /= w;

    screen.x = ( width / 2.0f ) + ( x * width / 2.0f );
    screen.y = ( height / 2.0f ) - ( y * height / 2.0f );

    return true;
}


Player GetLocalPlayer()
{
    return Player(OFFSET_LOCALPLAYER, true);
}

void GetViewMatrix()
{
    matrix = RPM<float*>(OFFSET_VIEWMATRIX_BASE);
}

vector<Player> BuildPlayerList(const Player& localPlayer)
{
    static int maxPlayers = RPM<int>(OFFSET_NUMPLAYERS);

    if (maxPlayers <= 0) return {};

    uintptr_t listPtr = static_cast<uintptr_t>( RPM<uint32_t>(OFFSET_PLAYERLIST) );

    if (!listPtr) return {};

    vector<Player> players;

    for (int i = 0; i < maxPlayers; i++)
    {
        uintptr_t entryAddress = listPtr + i * sizeof(uint32_t);
        uintptr_t playerPtr = static_cast<uintptr_t>(RPM<uint32_t>(entryAddress));

        if (!playerPtr) continue;

        PlayerStruct ps;

        if (!RPM(playerPtr, ps)) continue;

        Player p;
        p.internalStruct = std::make_unique<PlayerStruct>(ps);
        p.ptr = p.internalStruct.get();
        p.address = playerPtr;

        if (!p.IsValid() || !p.IsAlive() || p == localPlayer) continue;

        if (!WorldToScreen(p.ptr->positionHead, p.screenHead, matrix, screenWidth, screenHeight)) continue;
        if (!WorldToScreen(p.ptr->positionFeet, p.screenFeet, matrix, screenWidth, screenHeight)) continue;

        p.ComputeBoxDimensions();
        players.push_back(move(p));
    }


    return players;
}

vector<Entity> BuildEntityList()
{
    vector<Entity> entityList;

    int totalEntities = RPM<int>(OFFSET_ENTITIES_COUNT);

    uintptr_t entityArrayBase = static_cast<uintptr_t>( RPM<uint32_t>(OFFSET_ENTITIES) );

    for (int i = 0; i < totalEntities; i++)
    {
        uintptr_t entityAddress = entityArrayBase + i * sizeof(uint32_t);

        if (!entityAddress) continue;

        Entities rawEntity;

        if (!RPM(entityAddress, rawEntity)) continue;

        if (rawEntity.type < 3 || rawEntity.type > 9) continue;

        if (!rawEntity.spawned) continue;

        if (rawEntity.attribute > 1000) continue;

        Entity entity { };
        entity.position = Vector3(rawEntity.x, rawEntity.y, rawEntity.z - 2.0f);
        entity.type = static_cast<ItemType>( rawEntity.type );
        entity.attribute = rawEntity.attribute;

        if (!WorldToScreen(entity.position, entity.screenPosition, matrix, screenWidth, screenHeight)) continue;

        entityList.push_back(move(entity));
    }

    return entityList;
}

const char* GetItemName(ItemType type)
{
    switch (type)
    {
        case CLIPS:
            return "Clips";
            break;
        case AMMO:
            return "Ammo";
            break;
        case GRENADE:
            return "Grenade";
            break;
        case HEALTH:
            return "Health";
            break;
        case HELMET:
            return "Helmet";
            break;
        case ARMOUR:
            return "Armor";
            break;
        case AKIMO:
            return "Akimbo";
            break;
        default:
            return "Unknown";
            break;
    }
}


void DrawEsp(vector<Player>& players, vector<Entity>& entities)
{
    ImDrawList* drawList = ImGui::GetBackgroundDrawList();

    for (const Player& p : players)
    {
        p.DrawBox(drawList, 0.1f, 1.5f);
        p.DrawName(drawList);
        p.DrawHealthBar(drawList);
    }

    // If you are looking at this and in game you see the z position of the text is off that is intended.
    // I am not sure why but the position of the object does not match the entity position and I have no idea why.
    for (const Entity& e : entities)
    {
        const char* itemName = GetItemName(e.type);
        ImVec2 entSize = ImGui::CalcTextSize(itemName);
        ImVec2 entPos(e.screenPosition.x - entSize.x * 0.5f, e.screenPosition.y - entSize.y * 0.5f);
        drawList->AddText(entPos, IM_COL32(255, 255, 255, 255), itemName);
    }
}
