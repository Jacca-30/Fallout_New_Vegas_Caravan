#include "Player.h"
#include <iostream>

Player::Player(): deck(), hand(deck) {
	std::cout << "Type your nickname: ";
	std::cin >> name;
}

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

std::string Player::getPlayerName() {
	return this->name;
}

Player& Player::chooseTargetPlayer(Player& opponent) {
	int side;
	std::cout << "Choose whose Caravans to modify (1 - yours, 2 - opponents)" << std::endl;
	std::cin >> side;
	while (side != 1 && side != 2) {
		std::cout << "Invalid action. Choose whose Caravan to modify (1-2)" << std::endl;
		std::cin >> side;
	}
	if (side == 2) {
		return opponent;
	}
	return *this;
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

int Player::chooseAction() {
	int action;
	std::cout << "Choose the action (1-2)" << std::endl;
	std::cout << "1 - Discard card; 2 - Play on Caravan" << std::endl;
	std::cin >> action;
	while (action != 1 && action != 2) {
		std::cout << "Invalid action. Choose the action (1-2)" << std::endl;
		std::cin >> action;
	}
	return action;
}

int Player::chooseCaravan() {
	int caravanIndex;
	std::cout << "Choose a caravan (1-3): ";
	std::cin >> caravanIndex;
	while (caravanIndex < 1 || caravanIndex > 3) {
		std::cout << "Invalid caravan. Choose a caravan (1-3): ";
		std::cin >> caravanIndex;
	}
	return caravanIndex;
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
	Player& targetPlayer = chooseTargetPlayer(opponent);
	int num = chooseCardHand();
	Card* peekedCard = hand.peekCard(num);
	std::cout << "Card you chose: ";
	peekedCard->showCard();
	int action = chooseAction();
	if (action == 1) {
		hand.removeCard(num);
		std::cout << "Card discarded." << std::endl;
		hand.fillHand(deck);
	}
	else if(action == 2) {
		int caravanIndex = chooseCaravan();
		Caravan& targetCaravan = targetPlayer.caravans[caravanIndex - 1];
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
			hand.fillHand(deck);
		}
		else {
			std::cout << "Invalid move. Card remains in hand." << std::endl;
			playCard(opponent);
		}
	}
}