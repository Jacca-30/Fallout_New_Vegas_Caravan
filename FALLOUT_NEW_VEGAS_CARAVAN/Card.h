#pragma once
#include <memory>
#include <vector>

class Caravan;
class Player;

class Card {
protected:
    int value;
    char suit;
public:
    Card(int v, char s);
    virtual void showCard() = 0;
    virtual void effect(Caravan& caravan, int index) {};
    virtual void effect(Player& player, Player& opponent, Card* targetCard) {};
    virtual ~Card() = default;
    char getSuit() const;
    int getValue() const;
};

class ValueCard : public Card {
protected:
    std::vector<std::unique_ptr<Card>> attachedFaceCards;
    int bonus = 0;
public:
    ValueCard(int v, char s);
    void attachFaceCard(std::unique_ptr<Card> card);
    const std::vector<std::unique_ptr<Card>>& getFaceCards() const;
    void showAttachedFaceCards() const;
    void addBonus();
    int getBonus() const;
};

class NumericCard : public ValueCard {
public:
    NumericCard(int v, char s);
    void showCard() override;
    void effect(Caravan& caravan, int index) override;
};

class AceCard : public ValueCard {
public:
    AceCard(char s);
    void showCard() override;
    void effect(Caravan& caravan, int index) override;
};

class JackCard : public Card {
public:
    JackCard(char s);
    void showCard() override;
    void effect(Caravan& caravan, int index) override;
};

class QueenCard : public Card {
public:
    QueenCard(char s);
    void showCard() override;
    void effect(Caravan& caravan, int index) override;
};

class KingCard : public Card {
public:
    KingCard(char s);
    void showCard() override;
    void effect(Caravan& caravan, int index) override;
};

class JokerCard : public Card {
public:
    JokerCard(char s);
    void showCard() override;
    void effect(Player& player, Player& opponent, Card* targetCard) override;
};