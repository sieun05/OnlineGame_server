#pragma once
#include "head.h"
#include "Player.h"
#include <vector>

vector<Player> players;

Player* FindPlayer(const SOCKADDR_IN& fromAddr)
{
	for (auto& player : players) {
		if (player.addr.sin_addr.s_addr == fromAddr.sin_addr.s_addr &&
			player.addr.sin_port == fromAddr.sin_port)
		{
			return &player;
		}
	}
	return nullptr;
}

Player* AddPlayer(const SOCKADDR_IN& fromAddr)
{
	Player newPlayer(fromAddr, Vec2{ 0.0f, 0.0f }, 0.5f, 0.5f, RGB{ 1.0f, 0.0f, 0.0f });
	players.push_back(newPlayer);
	
	Player* p = &players.back();

	cout << "New player connected: "
		<< inet_ntoa(fromAddr.sin_addr) << ":" << ntohs(fromAddr.sin_port) << endl;

	return p;
}

void OnPacketRecv(const SOCKADDR_IN& fromAddr, const string& msg) 
{
	Player* p = FindPlayer(fromAddr);
	if (!p) {
		p = AddPlayer(fromAddr);
	}

	const float speed = 0.1f;

	if (msg == "MOVE|UP") p->pos.y += speed;
	else if (msg == "MOVE|DOWN") p->pos.y -= speed;
	else if (msg == "MOVE|LEFT") p->pos.x -= speed;
	else if (msg == "MOVE|RIGHT") p->pos.x += speed;
}