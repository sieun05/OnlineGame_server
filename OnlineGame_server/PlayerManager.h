#pragma once
#include "head.h"
#include "Player.h"
#include <vector>

uint32_t g_nextPlayerId = 1;
vector<Player> players;

void SendAssignIdPacket(SOCKET serverSocket, Player* p)
{
	string msg = "WELCOME|";
	msg += to_string(p->id);
	msg += "|";
	msg += to_string(p->pos.x) + "|" + to_string(p->pos.y);

	sendto(
		serverSocket,
		msg.c_str(),
		(int)msg.length(),
		0,
		(SOCKADDR*)&p->addr,
		sizeof(p->addr)
	);
}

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

Player* AddPlayer(SOCKET serverSocket, const SOCKADDR_IN& fromAddr)
{
	Player newPlayer(g_nextPlayerId++, fromAddr, Vec2{ 0.0f, 0.0f }, 0.5f, 0.5f, RGB{ 1.0f, 0.0f, 0.0f });
	players.push_back(newPlayer);
	
	Player* p = &players.back();

	cout << "New player ID=: " << p->id << " from: "
		<< inet_ntoa(fromAddr.sin_addr) << ":" << ntohs(fromAddr.sin_port) << endl;

	SendAssignIdPacket(serverSocket, p);

	return p;
}

void OnPacketRecv(SOCKET serverSocket, const SOCKADDR_IN& fromAddr, const string& msg) 
{
	Player* p = FindPlayer(fromAddr);
	if (!p) {
		p = AddPlayer(serverSocket, fromAddr);
	}

	if (msg == "QUIT") {
		cout << "Player ID " << p->id << " disconnected." << endl;
		players.erase(
			remove_if(players.begin(), players.end(),
				[p](const Player& player) { return player.id == p->id; }),
			players.end()
		);
		return;
	}

	const float speed = 0.1f;

	if (msg == "MOVE|UP") p->pos.y += speed;
	else if (msg == "MOVE|DOWN") p->pos.y -= speed;
	else if (msg == "MOVE|LEFT") p->pos.x -= speed;
	else if (msg == "MOVE|RIGHT") p->pos.x += speed;
}