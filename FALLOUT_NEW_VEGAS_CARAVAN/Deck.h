#pragma once

#include "Card.h"

class Deck {
private:
	std::vector<std::unique_ptr<Card>> deck;
public:
	Deck();
	void resetDeck();
	void shuffleDeck();
	bool empty() const;
	std::unique_ptr<Card> drawCard();
	void showDeck() const;
	uint8_t sizeOfDeck() const;
};
