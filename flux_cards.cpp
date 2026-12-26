// flux_cards_start.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <memory>
#include <stdexcept>
#include <utility>

using namespace std;

class Card {
private:
	char value;
	string suit;
	bool charge;

public:
	// Constructor to initialise a card
	Card(char letter, const string& planet, bool positive)
		: value(letter), suit(planet), charge(positive) {

		if (value < 'A' || value > 'E') {
			throw invalid_argument("Card value must be A to E");
		}
	}

	// Return the card letter
	char getValue() const {
		return value;
	}

	// Return the planet
	const string& getSuit() const {
		return suit;
	}

	// Return the card charge
	bool isPositive() const {
		return charge;
	}

	// Convert the letter into a numerical value
	int rank() const {
		return value - 'A' + 1;
	}
};


class Deck {
private:
    vector<unique_ptr<Card>> cards;

public:
    // Constructor generates all 50 unique cards
    Deck() {
        const string suits[] = {
            "Mercury", "Venus", "Mars", "Jupiter", "Saturn"
        };
        
        const string values = "ABCDE";

        for (const string& suit : suits) {
            for (char value : values) {

                cards.push_back(
                    make_unique<Card>(value, suit, true)
                );

                cards.push_back(
                    make_unique<Card>(value, suit, false)
                );
            }
        }
    }

    // Shuffle the deck
    void shuffle() {
        static mt19937 rng{ random_device{}() };
        std::shuffle(cards.begin(), cards.end(), rng);
    }

    // Return the number of remaining cards
    size_t remaining() const {
        return cards.size();
    }

    // Check whether the deck is empty
    bool empty() const {
        return cards.empty();
    }

    // Draw a card and transfer ownership
    unique_ptr<Card> draw() {

        if (empty()) {
            throw out_of_range("Cannot draw from an empty deck");
        }

        auto card = std::move(cards.back());
        cards.pop_back();

        return card;
    }
};

class Player {
private:
    string name;
    vector<unique_ptr<Card>> hand;
    int score = 0;

public:
    // Initialise the player's name
    explicit Player(const string& playerName)
        : name(playerName) {
    }

    // Draw a card from the deck
    void drawCard(Deck& deck) {
        hand.push_back(deck.draw());
    }

    // Display the player's hand size and score
    void showStatus() const {
        cout << name << " has " << hand.size()
            << " cards. Score: " << score << endl;
    }

    // Display the cards held by the player
    void showHand() const {

        cout << name << "'s hand:" << endl;

        for (size_t i = 0; i < hand.size(); ++i) {

            const Card& card = *hand[i];

            cout << i + 1 << ". "
                << card.getValue()
                << " of " << card.getSuit()
                << (card.isPositive() ? " (+)" : " (-)")
                << endl;
        }
    }
};

void play_game(Deck& deck) {

    // Create both players
    Player human("Human");
    Player computer("Computer");

    // Deal five cards to each player
    for (int i = 0; i < 5; ++i) {
        human.drawCard(deck);
        computer.drawCard(deck);
    }

    // Display player information
    human.showStatus();
    computer.showStatus();

    // Only reveal the human player's cards
    human.showHand();
}

int main() {

    Deck deck;

    cout << "Cards before dealing: "
        << deck.remaining() << endl;

    deck.shuffle();

    play_game(deck);

    cout << "Cards remaining: "
        << deck.remaining() << endl;
}
