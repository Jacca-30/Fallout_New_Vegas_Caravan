#include "Hand.h"
#include "Deck.h"
#include <iostream>

Hand::Hand() {}

Hand::Hand(Deck& deck) {
	hand.reserve(8);
	fillHand(deck);
}

bool Hand::empty() const {
	return hand.empty();
}

uint8_t Hand::handSize() const {
	return static_cast<uint8_t>(hand.size());
}

void Hand::showHand() const {
	for (const auto& card : hand) {
		card->showCard();
	}
}

Card* Hand::peekCard(int index) const {
	int adjIndex = index - 1;
	if (adjIndex < 0 || adjIndex >= hand.size()) {
		return nullptr;
	}
	return hand[adjIndex].get();
}

void Hand::fillHand(Deck& deck) {
	while (hand.size() < hand_cap && !deck.empty()) {
		auto card = deck.drawCard();
		if (card) hand.push_back(std::move(card));
		else break;
	}
}

std::unique_ptr<Card> Hand::drawCard(int index) {
	int adjIndex = index - 1;
	if (hand.empty() || (adjIndex >= hand.size() || adjIndex < 0)) return nullptr;
	auto chosenCard = std::move(hand[adjIndex]);
	hand.erase(hand.begin()+ adjIndex);
	return chosenCard;
}

void Hand::removeCard(int index) {
	int adjIndex = index - 1;
	if (hand.empty() || (adjIndex >= hand.size() || adjIndex < 0)) return;
	hand.erase(hand.begin() + adjIndex);
}