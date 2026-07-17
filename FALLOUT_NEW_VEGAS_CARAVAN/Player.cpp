#include "Player.h"
#include <iostream>

Player::Player(const std::string& name): name(name), deck(), hand(deck) {}

void Player::showPlayerDeck() const {
	deck.showDeck();
}

void Player::showPlayerHand() const {
	hand.showHand();
}

void Player::showPlayerCaravans() const {
	for (int i = 0; i < 3; ++i) {
		std::cout << "Caravan nr. " << i + 1 << std::endl;
		caravans[i].showCaravan();
		caravans[i].showSequence();
	}
}

int Player::chooseCardHand() {
	int num;
	std::cout << "Choose the card (1-8): ";
	std::cin >> num;
	while (num < 1 || num > hand.handSize()) {
		std::cout << "Invalid card. Choose the card (1-8): ";
		std::cin >> num;
	}
	return num;
}

int Player::chooseCardCaravan(Caravan& targetCaravan) {
	int num;
	std::cout << "Choose the number card from caravan to play on: ";
	std::cin >> num;
	while (num < 1 || num > targetCaravan.caravanSize()) {
		std::cout << "Invalid card. Choose the number card from caravan to play on: ";
		std::cin >> num;
	}
	return num;
}

void Player::playCard(Player& opponent) {
	int num = chooseCardHand();
	Card* peekedCard = hand.peekCard(num);
	std::cout << "Card you chose: ";
	peekedCard->showCard();
	std::cout << "Choose the action (1-2)" << std::endl;
	std::cout << "1 - Discard card; 2 - Play on Caravan" << std::endl;
	int action;
	std::cin >> action;
	while (action != 1 && action != 2) {
		std::cout << "Invalid action. Choose the action (1-2)" << std::endl;
		std::cin >> action;
	}
	if (action == 1) {
		hand.removeCard(num);
		std::cout << "Card discarded." << std::endl;
	}
	else if(action == 2) {
		int caravanIndex;
		std::cout << "Choose a caravan (1-3): ";
		std::cin >> caravanIndex;
		while (caravanIndex < 1 || caravanIndex > 3) {
			std::cout << "Invalid caravan. Choose a caravan (1-3): ";
			std::cin >> caravanIndex;
		}
		Caravan& targetCaravan = caravans[caravanIndex - 1];
		if (targetCaravan.canAcceptCard(*peekedCard)) {
			std::unique_ptr<Card> card = hand.drawCard(num);
			int index = -1;
			if (card->getValue() >= 1) {
				card->effect(targetCaravan,-1);
				targetCaravan.addNumberCard(move(card));
			}
			else if (dynamic_cast<JackCard*>(card.get())) {
				index = chooseCardCaravan(targetCaravan);
				card->effect(targetCaravan, index);
			}
			else if (dynamic_cast<QueenCard*>(card.get())) {
				index = targetCaravan.caravanSize();
				card->effect(targetCaravan, index);
				targetCaravan.addFaceCard(move(card), index);
			}
			else if (dynamic_cast<JokerCard*>(card.get())) {
				index = chooseCardCaravan(targetCaravan);
				Card* targetCard = targetCaravan.getCard(index - 1);
				card->effect(*this, opponent, targetCard);
				targetCaravan.addFaceCard(move(card), index);
			}
			else {
				index = chooseCardCaravan(targetCaravan);
				card->effect(targetCaravan, index);
				targetCaravan.addFaceCard(move(card), index);
			}
			std::cout << "Card played on Caravan " << caravanIndex << "." << std::endl;
		}
		else {
			std::cout << "Invalid move. Card remains in hand." << std::endl;
		}
	}
}