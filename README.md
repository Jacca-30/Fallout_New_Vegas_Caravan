# Fallout: New Vegas Caravan (C++ CLI)

A C++ command-line implementation of the Caravan card game from *Fallout: New Vegas*.

This project recreates the core mechanics of Caravan, including:

* Card representation and effects
* Deck creation and shuffling
* Turn-based gameplay
* Caravan management and validation
* Scoring system for players and caravans

The project was created to practice object-oriented design, game logic implementation using C++.

## Classes and Responsibilities

### Card

Represents individual cards and their behavior.

Two main card categories exist:

**Value Cards**

* Numerical cards (1-10) and Ace.
* Add their numerical value to a Caravan.
* Can act as hosts for face card effects.

**Face Cards**

* Jack, Queen, King, and Joker.
* Applied to value cards to trigger special effects on a Caravan.

---

### Deck

Responsible for card collection management.

Responsibilities:

* Creates a standard deck of 54 cards.
* Stores and manages cards.
* Shuffles cards.
* Draws cards for players.

---

### Hand

Represents a player's available cards.

Responsibilities:

* Holds up to 8 cards.
* Allows players to select cards to play.
* Adds new cards drawn from the deck.
* Removes played cards.

---

### Caravan

Represents one of the three caravans controlled by a player.

Responsibilities:

* Stores cards placed in the caravan.
* Executes face card effects.
* Determines whether a caravan has been sold.
* Calculates caravan value.
* Enforces Caravan rules:

  * Caravan direction is determined after the second value card is placed.
  * Value cards must follow either ascending or descending order.
  * Face cards can only be attached to value cards.
  * Caravan value is recalculated after every change.

---

### Player

Represents a player in the game.

Responsibilities:

* Owns a deck, hand, and three caravans.
* Performs moves using cards from their hand.
* Can play cards on their own caravans or opponents' caravans.

---

### Game

Controls the overall game flow.

Responsibilities:

* Manages player turns.
* Coordinates interactions between players and caravans.
* Determines the winner by comparing opposing caravans.
* Ends the game when victory conditions are met.
