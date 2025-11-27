#pragma once
#include <vector>

std::vector<Player> BuildPlayerList(const Player& localPlayer); 

std::vector<Entity> BuildEntityList();

Player GetLocalPlayer();

void DrawEsp(std::vector<Player>& players, std::vector<Entity>& entities);

void GetViewMatrix();