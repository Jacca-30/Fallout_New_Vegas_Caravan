A C++ CLI implementation of the Caravan card game from Fallout: New Vegas.

This project recreates the Caravan card game mechanics, including:

- Card representation
- Deck shuffling
- Turn-based gameplay
- Scoring system for Caravan and Player scores

This project was created to practice object-oriented design using C++.

Classes and their responsibilities:

- Card:
  - Holds data about cards' value and face, calls effects on Caravan.
  - Two types of cards:
    - Value (Numerical 1-10; Ace): add value to the Caravan using their own numerical value. Also act as a container for effect cards.
    - Face (Jack, Queen, King, Joker): used on Value cards, calls effects on Caravan.  
- Deck:
  - Creates a deck of 54 cards.
  - Shuffles cards.
  - Draws cards to the Players' hand.  
- Hand:
  - Holds 8 cards.
  - Draws cards to the Caravan.
  - Can remove card by players' choice.
  - Adds cards from the deck.
- Caravan:
  - Holds 3 Caravans.
  - Executes face card effects.
  - Checks if Caravan is sold.
  - Calculates Caravans' value.
  - Holds the game logic and rules:
    - The caravans' order is determined after 2nd placed value card.
    - Face cards can be used only on value cards.
  - Validates the correctness of Caravan:
    - All value cards go either in ascending or descending order.
    - Recalculates value of the Caravan.
- Player
  - Holds his own deck of cards, 3 Caravans and a hand.
  - Makes moves on his own or enemys' Caravans using his hand cards.
- Game
  - Controls player turs.
  - Determines the winner of the game by comparing opposing players' Caravans.
  - Ends the game when winner is determined.
