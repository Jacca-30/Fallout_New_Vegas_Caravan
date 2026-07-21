#include "Game.h"
#include <iostream>

Game::Game() : player1(), player2() {}

void Game::gameFlow()
{
	while (true) {
		playerTurn(player1, player2);
		if (determineWinner()) {
			endGame(player1, player2);
			break;
		}

		playerTurn(player2, player1);
		if (determineWinner()) {
			endGame(player2, player1);
			break;
		}
	}
}

void Game::playerTurn(Player& active, Player& opponent) const 
{
	std::system("cls");
	std::cout << opponent.getPlayerName() << "'s Caravans: " << std::endl;
	opponent.showPlayerCaravans();
	std::cout << std::endl;
	std::cout << active.getPlayerName() << "'s Caravans: " << std:: endl;
	active.showPlayerCaravans();
	std::cout << std::endl;
	std::cout << active.getPlayerName() << "'s hand: " << std::endl;
	active.showPlayerHand();
	std::cout << std::endl;
	active.playCard(opponent);
}

void Game::endGame(Player& winner, Player& loser) const
{
	std::system("cls");
	std::cout << "Game over. Winner of this match: " << winner.getPlayerName() << std::endl;
	std::cout << winner.getPlayerName() << "'s scores: ";
	for (int i = 0; i < 3; i++) {
		std::cout << winner.caravans[i].valueOfCaravan() << ' ';
	}
	std::cout << std::endl;
	std::cout << loser.getPlayerName() << "'s scores: ";
	for (int i = 0; i < 3; i++) {
		std::cout << loser.caravans[i].valueOfCaravan() << ' ';
	}
}

bool Game::determineWinner() 
{
	int player1_count = 0, player2_count = 0;

	for (int i = 0; i < 3; i++) {
		bool p1Sold = player1.caravans[i].isSold(), p2Sold = player2.caravans[i].isSold();
		int p1Value = player1.caravans[i].valueOfCaravan(), p2Value = player2.caravans[i].valueOfCaravan();

		if (!p1Sold) {
			if (!p2Sold) {
				continue;
			}
			else {
				player2_count++;
			}
		}
		else {
			if (!p2Sold) {
				player1_count++;
			}
			else {
				if (p1Value == p2Value) {
					continue;
				}
				else if (p1Value > p2Value) {
					player1_count++;
				}
				else {
					player2_count++;
				}
			}
		}
	}

	if (player1_count >= 2 && player1_count > player2_count) {
		return true;
	}
	else if (player2_count >= 2 && player2_count > player1_count) {
		return true;
	}
	return false;
}
