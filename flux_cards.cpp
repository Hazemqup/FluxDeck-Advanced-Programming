// flux_cards_start.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <memory>
#include <stdexcept>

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


using Deck = vector<unique_ptr<Card>>;

void create_deck(Deck& flux_deck);
void shuffle_cards(Deck& flux_deck);
void test_shuffle(const Deck& flux_deck);
void play_game(const Deck& flux_deck);



int main()
{

	// Create a deck using smart pointers for automatic memory management
	Deck flux_deck;

	//populate the vector with cards
	create_deck(flux_deck);

	//shuffle the cards
	cout << "Before Shuffle" << endl;
	//test with the first few
	test_shuffle(flux_deck);

	shuffle_cards(flux_deck);
	cout << "After Shuffle" << endl;
	test_shuffle(flux_deck);
	play_game(flux_deck);
}

void play_game(const Deck& flux_deck) {
	const Card& computer_card = *flux_deck[0];
	const Card& human_card = *flux_deck[1];

	int computer_value = computer_card.rank();
	int human_value = human_card.rank();
	if (computer_value > human_value) {
		cout << "Computer wins!";
	}
	else if (human_value > computer_value) {
		cout << "Human wins!";
	}
	else {
		cout << "A draw!";
	}
}


void create_deck(Deck& flux_deck) {

	const string suits[] = {
		"Mercury", "Venus", "Mars", "Jupiter", "Saturn"
	};

	const string values = "ABCDE";

	// Generate every possible card combination
	for (const string& suit : suits) {
		for (char value : values) {

			// Create a positive card
			flux_deck.push_back(
				make_unique<Card>(value, suit, true)
			);

			// Create a negative card
			flux_deck.push_back(
				make_unique<Card>(value, suit, false)
			);
		}
	}
}

void test_shuffle(const Deck& flux_deck) {

	for (int i = 0; i < 5; i++) {

		cout << flux_deck[i]->getValue()
			<< " of " << flux_deck[i]->getSuit()
			<< " with a "
			<< flux_deck[i]->isPositive()
			<< " charge" << endl;
	}
}

// Shuffle the deck by reference without copying cards
void shuffle_cards(Deck& flux_deck) {
	static std::mt19937 rng{ std::random_device{}() };
	std::shuffle(flux_deck.begin(), flux_deck.end(), rng);
}

