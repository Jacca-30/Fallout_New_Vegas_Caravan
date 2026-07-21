#pragma once

#include "Deck.h"
#include "Hand.h"
#include "Caravan.h"
#include <string>

class Player {
private:
	Deck deck;
	Hand hand;
	std::string name;
public:
	Caravan caravans[3];
	Player();
	void showPlayerDeck() const;
	void showPlayerHand() const;
	void showPlayerCaravans() const;
	std::string getPlayerName();
	Player& chooseTargetPlayer(Player& opponent);
	int chooseCardHand();
	int chooseAction();
	int chooseCaravan();
	int chooseCardCaravan(Caravan& targetCaravan);
	void playCard(Player& opponent);
};