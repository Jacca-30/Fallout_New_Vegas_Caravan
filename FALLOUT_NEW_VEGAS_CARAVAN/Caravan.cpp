#include "Caravan.h"
#include "Hand.h"
#include "Player.h"
#include <iostream>

Caravan::Caravan(): isDescending(false), caravanSuit('_'), caravanValue(0) {}

Card* Caravan::getCard(int index) {
    Card* cardPtr = caravan[index].get();
    return cardPtr;
}

bool Caravan::isSold() const {
    return caravanValue > 20 && caravanValue < 27;
}

void Caravan::showCaravan() const {
	for (const auto& cardPtr : caravan) {
		cardPtr->showCard();
        const ValueCard* valCard = dynamic_cast<const ValueCard*>(cardPtr.get());
        if (valCard) {
            valCard->showAttachedFaceCards();
        }
	}
    std::cout << "Value of this caravan: " << this->valueOfCaravan() << std::endl;
}

void Caravan::showSequence() const {
    if (!isDescending) std::cout << "Caravan sequence: Ascending" << std::endl;
    else std::cout << "Caravan sequence: Descending" << std::endl;
}

int Caravan::valueOfCaravan() const {
	return caravanValue;
}

int Caravan::caravanSize() const {
	return static_cast<int>(caravan.size());
}

void Caravan::addNumberCard(std::unique_ptr<Card> card) {
	caravan.push_back(move(card));
}

void Caravan::addFaceCard(std::unique_ptr<Card> card, int index) {
    int adjIndex = index - 1;
    Card* targetCardPtr = caravan[adjIndex].get();
    ValueCard* valCardPtr = static_cast<ValueCard*>(targetCardPtr);
    if (!valCardPtr) {
        std::cout << "Error: Target is not a NumericCard." << std::endl;
        return;
    }
    valCardPtr->attachFaceCard(std::move(card));
}

bool Caravan::canAcceptCard(Card& card) {
    if (caravanSize() == 0) {
        return card.getValue() >= 1;
    }
    else if (caravanSize() == 1) {
        Card* firstCard = caravan[0].get();
        if (firstCard->getValue() == card.getValue()) return false;
        isDescending = firstCard->getValue() > card.getValue();
        return true;
    }
    else {
        Card* lastCard = caravan.back().get();
        if (isDescending && card.getValue() >= 1) {
            return card.getValue() < lastCard->getValue();
        }
        else if(!isDescending && card.getValue() >= 1){
            return card.getValue() > lastCard->getValue();
        }
        else {
            return true;
        }
    }
}

void Caravan::addValue(int amount) {
	this->caravanValue += amount;
}

void Caravan::validateStack(int index) {
    if (index < 0 || index >= caravan.size()) return;
    int i = index;
    if (i > 0) --i;
    while (i < caravan.size() - 1) {
        int curr = caravan[i]->getValue();
        int next = caravan[i + 1]->getValue();
        ValueCard* nextCardPtr = dynamic_cast<ValueCard*>(caravan[i + 1].get());
        if ((isDescending && curr <= next) || (!isDescending && curr >= next)) {
            caravanValue -= nextCardPtr->getValue() + nextCardPtr->getBonus();
            caravan.erase(caravan.begin() + (i + 1));
        }
        else {
            ++i;
        }
    }
}

void Caravan::removeCard(int index) {
    if (caravan.empty() || (index >= caravan.size() || index < 0)) return;
    Card* targetCardPtr = caravan[index].get();
    ValueCard* valCardPtr = static_cast<ValueCard*>(targetCardPtr);
    for (auto it = valCardPtr->getFaceCards().rbegin(); it != valCardPtr->getFaceCards().rend(); ++it) {
        Card* faceCard = it->get();
        if (dynamic_cast<QueenCard*>(faceCard)) {
            this->changeSequence();
        }
    }
    caravanValue -= valCardPtr->getValue()+ valCardPtr->getBonus();
    caravan.erase(caravan.begin() + index);
    validateStack(index);
}

void Caravan::changeSequence() {
    this->isDescending = !(isDescending);
}

void Caravan::removeCards(Card* targetCard) {
    if (targetCard->getValue() == 1) { // Ace card, so it removes the cards that has same suit as Ace card from the table
        char targetSuit = targetCard->getSuit();

        for (int j = caravanSize() - 1; j >= 0; --j) {
            if (getCard(j) == targetCard) {
                continue;
            }
            else if (getCard(j)->getSuit() == targetSuit) {
                removeCard(j);
            }
        }
    }
    else { // Numeric card, so it removes the numeric cards of the same value as target from the table
        int targetValue = targetCard->getValue();

        for (int j = caravanSize() - 1; j >= 0; --j) {
            if (getCard(j) == targetCard) {
                continue;
            }
            if (getCard(j)->getValue() == targetValue) {
                removeCard(j);
            }
        }
    }
}