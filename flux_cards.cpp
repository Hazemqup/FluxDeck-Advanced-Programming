// flux_cards_start.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>


using namespace std;

struct Card {
	char value;
	string suit;
	bool charge;
};

void create_deck(vector <Card*>& flux_deck);
void shuffle_cards(vector <Card*>& flux_deck);
void test_shuffle(vector <Card*>& flux_deck); //this function is only for demo purposes
void play_game(vector <Card*>& flux_deck);
int get_card_value(char card_value);



int main()
{


	//create a vector of pointers to a card struct
	//in real life we do not make copies of cards as we play, so it makes sense to use pointers
	vector<Card*> flux_deck;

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

void play_game(vector <Card*>& flux_deck) {
	Card* computer_card = flux_deck[0];
	Card* human_card = flux_deck[1];

	int computer_value = get_card_value(computer_card->value);
	int human_value = get_card_value(human_card->value);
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

int get_card_value(char the_card_value) {
	int int_value;
	switch (the_card_value) {
	case 'A':
		int_value = 1 ;
		break;
	case 'B':
		int_value = 2;
		break;
	case 'C':
		int_value = 3;
		break;
	case 'D':
		int_value = 4;
		break;
	case 'E':
		int_value = 5;
		break;
	}
	return int_value;
}

void create_deck(vector<Card*>& flux_deck) {

	const string suits[] = {
		"Mercury", "Venus", "Mars", "Jupiter", "Saturn"
	};

	const string values = "ABCDE";

	// Generate every possible card combination
	for (const string& suit : suits) {
		for (char value : values) {

			// Create a positive card
			flux_deck.push_back(new Card{ value, suit, true });

			// Create a negative card
			flux_deck.push_back(new Card{ value, suit, false });
		}
	}
}

void test_shuffle(vector <Card*>& flux_deck) {
	//notice the two different ways of writing the values of the cards
	for (int i = 0; i < 5; i++) {
		cout << flux_deck[i]->value << " of " << (*flux_deck[i]).suit << " with a " << (*flux_deck[i]).charge << " charge" << endl;
	}
}

//we send in a vector of points - no need to return a value
void shuffle_cards(vector <Card*>& flux_deck) {
	static std::mt19937 rng{ std::random_device{}() };
	std::shuffle(flux_deck.begin(), flux_deck.end(), rng);
}

