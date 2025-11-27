#include <cstdint>
#include "Player.h"
#include "memory.h"

Player::Player(uintptr_t playerPtr)
{
    if (playerPtr == 0) return;

    std::unique_ptr<PlayerStruct> temp = std::make_unique<PlayerStruct>();

    if (!RPM(playerPtr, *temp)) return;

    ptr = temp.get();
    internalStruct = std::move(temp);
    address = playerPtr;
}

Player::Player(uintptr_t offset, bool isOffset)
{
    if (!isOffset) return;

    uint32_t ptr32 = RPM<uint32_t>(offset);
    uintptr_t playerPtr = static_cast<uintptr_t>( ptr32 );

    if (playerPtr == 0) return;

    std::unique_ptr<PlayerStruct> temp = std::make_unique<PlayerStruct>();

    if (!RPM(playerPtr, *temp)) return;

    ptr = temp.get();
    internalStruct = std::move(temp);
    address = playerPtr;
}


bool Player::IsValid() const
{
    return this->ptr != nullptr;
}

bool Player::IsAlive() const
{
    return ptr->health > 0;
}

bool Player::IsEnemy(const Player& localPlayer) const
{
    return isEnemy;
}

bool Player::IsVisible(int currentFrame) const
{
    return ptr->lastVisibleFrame >= currentFrame;
}

void Player::ComputeBoxDimensions()
{
    boxHeight = screenFeet.y - screenHead.y;
    boxWidth = boxHeight * 0.5f;
}


ImVec2 Player::GetBoxTopLeft() const
{
    return ImVec2(screenHead.x - boxWidth / 2, screenHead.y);
}

ImVec2 Player::GetBoxBottomRight() const
{
    return ImVec2(screenHead.x + boxWidth / 2, screenFeet.y);
}

void Player::DrawBox(ImDrawList* drawList, float rounding, float thickness) const
{
    drawList->AddRect(GetBoxTopLeft(), GetBoxBottomRight(), IM_COL32(255, 0, 0, 255), 0.0f, 0, 1.0f);
}

void Player::DrawHealthBar(ImDrawList* drawList) const
{
    ImVec2 topLeft = GetBoxTopLeft();
    ImVec2 bottomRight = GetBoxBottomRight();

    float barHeight = boxHeight * ((float)ptr->health / 100.0f );
    ImVec2 barStart = { topLeft.x - 4, bottomRight.y - barHeight };
    ImVec2 barEnd = { topLeft.x - 2, bottomRight.y };

    drawList->AddRectFilled(barStart, barEnd, IM_COL32(0, 255, 0, 255));
    drawList->AddRect(ImVec2(barStart.x, topLeft.y), ImVec2(barEnd.x, bottomRight.y), IM_COL32(255, 255, 255, 100));
}

void Player::DrawName(ImDrawList* drawList) const
{
    ImVec2 topLeft = GetBoxTopLeft();
    float centerX = topLeft.x + boxWidth * 0.5f;
    const char* text = ptr->name;
    ImVec2 textSize = ImGui::CalcTextSize(text);
    ImVec2 pos = ImVec2(centerX - textSize.x * 0.5f, topLeft.y - 18.0f);
    drawList->AddText(pos, IM_COL32(255, 255, 255, 255), text);
}


Player::Player()
{
    address = 0;
    ptr = nullptr;
    screenHead = Vector2(0);
    screenFeet = Vector2(0);
    isEnemy = false;
    distance = 0;
    boxHeight = 0;
    boxWidth = 0;
    distanceToAim = 0;
    internalStruct = nullptr;
}

Player::Player(const Player& other)
{
    address = other.address;
    ptr = other.ptr;
    screenHead = other.screenHead;
    screenFeet = other.screenFeet;
    isEnemy = other.isEnemy;
    isVisible = other.isVisible;
    distance = other.distance;
    boxHeight = other.boxHeight;
    boxWidth = other.boxWidth;
    distanceToAim = other.distanceToAim;

    if (other.internalStruct)
    {
        internalStruct = std::make_unique<PlayerStruct>(*other.internalStruct); // Don't really get the point of this internal structure 
    }
    else
    {
        internalStruct = nullptr;
    }
}

Player::Player(Player&& other) noexcept
{
    internalStruct = std::move(other.internalStruct);
    ptr = internalStruct.get();
    address = other.address;
    screenHead = other.screenHead;
    screenFeet = other.screenFeet;
    isEnemy = other.isEnemy;
    isVisible = other.isVisible;
    distance = other.distance;
    boxHeight = other.boxHeight;
    boxWidth = other.boxWidth;
    distanceToAim = other.distanceToAim;
}

Player& Player::operator=(const Player& other)
{
    if (this == &other) return *this;

    internalStruct = std::make_unique<PlayerStruct>(*other.internalStruct);
    ptr = internalStruct.get();
    address = other.address;
    screenHead = other.screenHead;
    screenFeet = other.screenFeet;
    isEnemy = other.isEnemy;
    isVisible = other.isVisible;
    distance = other.distance;
    boxHeight = other.boxHeight;
    boxWidth = other.boxWidth;
    distanceToAim = other.distanceToAim;
}

Player& Player::operator=(Player&& other) noexcept
{
    if (this == &other) return *this;

    internalStruct = std::make_unique<PlayerStruct>(*other.internalStruct);
    ptr = internalStruct.get();
    address = other.address;
    screenHead = other.screenHead;
    screenFeet = other.screenFeet;
    isEnemy = other.isEnemy;
    isVisible = other.isVisible;
    distance = other.distance;
    boxHeight = other.boxHeight;
    boxWidth = other.boxWidth;
    distanceToAim = other.distanceToAim;
}
