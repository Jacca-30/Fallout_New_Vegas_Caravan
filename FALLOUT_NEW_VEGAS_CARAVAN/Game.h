#pragma once
#include "Player.h"

class Game {
private:
	Player player1;
	Player player2;
public:
	Game(const std::string& name1, const std::string& name2) : player1(name1), player2(name2) {}
	void gameFlow();
	void gameState();
};