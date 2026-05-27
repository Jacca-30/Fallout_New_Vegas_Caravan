#include "Deck.h"
#include <iostream>
#include <algorithm>
#include <random>

Deck::Deck() {
	resetDeck();
}

void Deck::resetDeck() {
	deck.clear();
	deck.reserve(54);
	const char suits[] = { 'H','S','D','C' };
	for (char suit : suits) {
		for (int value = 2; value <= 10; ++value) {
			deck.push_back(std::make_unique<NumericCard>(value, suit));
		}
		deck.push_back(std::make_unique<JackCard>(suit));
		deck.push_back(std::make_unique<QueenCard>(suit));
		deck.push_back(std::make_unique<KingCard>(suit));
		deck.push_back(std::make_unique<AceCard>(suit));
	}
	for (int i = 0; i < 2; ++i) {
		deck.push_back(std::make_unique<JokerCard>('J'));
	}
	shuffleDeck();
}

void Deck::shuffleDeck() {
	std::random_device rd;
	std::mt19937 g(rd());
	std::shuffle(deck.begin(), deck.end(), g);
}

void Deck::showDeck() const{
	for (const auto& card: deck) {
		card->showCard();
	}
}

bool Deck::empty() const {
	return deck.empty();
}

std::unique_ptr<Card> Deck::drawCard() {
	if (deck.empty()) return nullptr;
	auto topCard = std::move(deck.back());
	deck.pop_back();
	return topCard;
}

uint8_t Deck::sizeOfDeck() const{
	return static_cast<uint8_t>(deck.size());
}