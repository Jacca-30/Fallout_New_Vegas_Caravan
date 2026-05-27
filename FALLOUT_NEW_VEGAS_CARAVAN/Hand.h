#pragma once

#include "Card.h"

class Deck;

class Hand {
private:
	std::vector<std::unique_ptr<Card>> hand;
	const uint8_t hand_cap = 8;
public:
	Hand();
	Hand(Deck& deck);
	bool empty() const;
	uint8_t handSize() const;
	void showHand() const;
	void fillHand(Deck& deck);
	std::unique_ptr<Card> drawCard(int index);
	Card* peekCard(int index) const;
	void removeCard(int index);
};