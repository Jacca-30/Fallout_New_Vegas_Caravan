#include <iostream>
#include <memory>
#include "Game.h"

using namespace std;

int main() {
    Game game("Lolek", "Bolek");
    game.gameFlow();
    
    return 0;
}