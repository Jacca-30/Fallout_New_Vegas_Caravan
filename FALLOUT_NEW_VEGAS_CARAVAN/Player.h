#pragma once

#include "Deck.h"
#include "Hand.h"
#include "Caravan.h"
#include <string>

class Player {
private:
	Deck deck;
	Hand hand;
	const std::string name;
public:
	Caravan caravans[3];
	Player(const std::string& name);
	void showPlayerDeck() const;
	void showPlayerHand() const;
	void showPlayerCaravans() const;
	int chooseCardHand();
	int chooseCardCaravan(Caravan& targetCaravan);
	void playCard(Player& opponent);
};