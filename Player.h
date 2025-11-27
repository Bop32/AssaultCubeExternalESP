#pragma once

#include <memory>
#include "structs.h"
#include "render.h"

struct PlayerStruct;

class Player
{
public:
    std::unique_ptr<PlayerStruct> internalStruct;
    PlayerStruct* ptr = nullptr;
    uintptr_t address = 0;

    Vector2 screenHead = {};
    Vector2 screenFeet = {};
    bool isEnemy = false;
    bool isVisible = false;
    float distance = 0.f;
    float boxHeight = 0.f;
    float boxWidth = 0.f;
    float distanceToAim = 0.f;

    Player(uintptr_t address);
    Player(uintptr_t offset, bool isOffset);
    Player();

    bool IsValid() const;
    bool IsAlive() const;
    bool IsEnemy(const Player& localPlayer) const;
    bool IsVisible(int currentFrame) const;

    void SetHealth(int value) const;
    void SetAmmo(int value) const;

    void ComputeBoxDimensions();
    ImVec2 GetBoxTopLeft() const;
    ImVec2 GetBoxBottomRight() const;
    void DrawBox(ImDrawList* drawList, float rounding, float thickness) const;
    void DrawHealthBar(ImDrawList* drawList) const;
    void DrawName(ImDrawList* drawList) const;
    void DrawSnapline(ImDrawList* drawList) const;


    bool operator==(const Player& other) const
    {
        return this->address == other.address;
    }

    Player(const Player& other);            // COPY constructor
    Player(Player&& other) noexcept;        // MOVE constructor
    Player& operator=(const Player& other); // COPY assignment
    Player& operator=(Player&& other) noexcept; // MOVE assignment
};