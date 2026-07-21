#pragma once
#include "Player.h"

class Game {
private:
	Player player1;
	Player player2;
public:
	Game();
	void gameFlow();
	void playerTurn(Player& player, Player& opponent) const;
	bool determineWinner();
	void endGame(Player& winner, Player& loser) const;
};