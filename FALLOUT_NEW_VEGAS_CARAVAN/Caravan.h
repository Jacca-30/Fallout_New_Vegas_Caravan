#pragma once

#include "Card.h"

class Hand;
class Player;

class Caravan {
private:
	std::vector<std::unique_ptr<Card>> caravan;
	bool isDescending;
	char caravanSuit;
	int caravanValue;
public:
	Caravan();
	bool isSold() const;
	int caravanSize() const;
	Card* getCard(int index);
	void showCaravan() const;
	void showSequence() const;
	int valueOfCaravan() const;
	void addNumberCard(std::unique_ptr<Card> card);
	void addFaceCard(std::unique_ptr<Card> card, int index);
	void addValue(int amount); // King and ValueCard
	bool canAcceptCard(Card& card);
	void removeCard(int index); // Jack
	void changeSequence(); // Queen
	void validateStack(int index);
	void removeCards(Card* targetCard); // Joker
};