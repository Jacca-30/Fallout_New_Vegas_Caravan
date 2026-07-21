#include <iostream>
#include "Card.h"
#include "Caravan.h"
#include "Player.h"

Card::Card(int v, char s) : value(v), suit(s) {}

char Card::getSuit() const {
    return suit;
}
int Card::getValue() const {
    return value;
}

ValueCard::ValueCard(int v, char s) : Card(v, s) {}

void ValueCard::showAttachedFaceCards() const {
    for (const auto& card : attachedFaceCards) {
        card->showCard();
    }
}
const std::vector<std::unique_ptr<Card>>& ValueCard::getFaceCards() const {
    return attachedFaceCards;
}
void ValueCard::attachFaceCard(std::unique_ptr<Card> card) {
    attachedFaceCards.push_back(move(card));
}
int ValueCard::getBonus() const {
    return bonus;
}
void ValueCard::addBonus() {
    if (bonus == 0) bonus += value;
    else bonus *= 2;
}

NumericCard::NumericCard(int v, char s) : ValueCard(v, s) {}
void NumericCard::showCard()
{
    std::cout << value << " of " << suit << std::endl;
}
void NumericCard::effect(Caravan& caravan, int index)
{
    int amount = this->getValue();
    caravan.addValue(amount);
}

AceCard::AceCard(char s) : ValueCard(1, s) {}
void AceCard::showCard()
{
    std::cout << "Ace" << " of " << suit << std::endl;
}
void AceCard::effect(Caravan& caravan, int index)
{
    int amount = this->getValue();
    caravan.addValue(amount);
}

JackCard::JackCard(char s) : Card(0, s) {}
void JackCard::showCard()
{
    std::cout << "Jack" << " of " << suit << std::endl;
}
void JackCard::effect(Caravan& caravan, int index)
{
    int adjIndex = index - 1;
    caravan.removeCard(adjIndex);
}

QueenCard::QueenCard(char s) : Card(0, s) {}
void QueenCard::showCard()
{
    std::cout << "Queen" << " of " << suit << std::endl;
}
void QueenCard::effect(Caravan& caravan, int index)
{
    caravan.changeSequence();
}

KingCard::KingCard(char s) : Card(0, s) {}
void KingCard::showCard()
{
    std::cout << "King" << " of " << suit << std::endl;
}
void KingCard::effect(Caravan& caravan, int index)
{
    int adjIndex = index - 1;
    Card* targetCard = caravan.getCard(adjIndex);
    ValueCard* valCard = static_cast<ValueCard*>(targetCard);
    valCard->addBonus();
    caravan.addValue(valCard->getBonus());
}

JokerCard::JokerCard(char s) : Card(0, s) {}
void JokerCard::showCard()
{
    std::cout << "Joker" << " of just " << suit << std::endl;
}
void JokerCard::effect(Player& player, Player& opponent, Card* targetCard)
{
    for (int i = 0; i < 3; i++) {
        player.caravans[i].removeCards(targetCard);
        opponent.caravans[i].removeCards(targetCard);
    }
}