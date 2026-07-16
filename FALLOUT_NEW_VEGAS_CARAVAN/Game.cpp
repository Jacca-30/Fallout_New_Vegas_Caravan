#include "Game.h"
#include <iostream>

void Game::gameFlow() {
	while (true) {
		player1.showPlayerHand();
		std::cout << std::endl;
		player1.showPlayerCaravans();
		std::cout << std::endl;
		player1.playCard(player2);
		std::cout << std::endl;
		player1.showPlayerCaravans();
		std::cout << std::endl;
	}
}
