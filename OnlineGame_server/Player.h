#pragma once
#include "head.h"


struct Player {
	Player() = default;
	Player(uint32_t g_nextPlayerId, SOCKADDR_IN addr, Vec2 pos, float width, float height, RGB color)
		: id{ g_nextPlayerId }, addr(addr), pos(pos), width(width), height(height), color(color) {
	}
	~Player() = default;
	Player(const Player& other) = default;
	Player& operator=(const Player& other) = default;

	uint32_t id;
	SOCKADDR_IN addr;
	Vec2 pos;
	float width, height;
	RGB color;
};