#include <iostream>
#include <memory>
#include "Deck.h"
#include "Hand.h"
#include "Caravan.h"
#include "Player.h"

using namespace std;

int main() {
    Player player1("Rolka");
    player1.showPlayerDeck();
    cout << endl;
    player1.showPlayerHand();
    cout << endl;
    player1.showPlayerCaravans();
    player1.playCard();
    player1.showPlayerCaravans();
    player1.showPlayerHand();
    cout << endl;
    player1.showPlayerCaravans();
    player1.playCard();
    player1.showPlayerCaravans();
    player1.showPlayerHand();
    cout << endl;
    player1.showPlayerCaravans();
    player1.playCard();
    player1.showPlayerCaravans();
    player1.showPlayerHand();
    cout << endl;
    player1.showPlayerCaravans();
    player1.playCard();
    player1.showPlayerCaravans();
    player1.showPlayerHand();
    cout << endl;
    player1.showPlayerCaravans();
    player1.playCard();
    player1.showPlayerCaravans();
    player1.showPlayerHand();
    cout << endl;
    player1.showPlayerCaravans();
    player1.playCard();
    player1.showPlayerCaravans();
    player1.showPlayerHand();
    cout << endl;
    player1.showPlayerCaravans();
    player1.playCard();
    player1.showPlayerCaravans();
    player1.showPlayerHand();


    
    return 0;
}