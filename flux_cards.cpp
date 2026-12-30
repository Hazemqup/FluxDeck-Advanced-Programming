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
#include <sstream>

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

// Circular planet order used for deck creation and Stage 2
const string planets[] = {
	"Mercury", "Venus", "Mars", "Jupiter", "Saturn"
};

class Deck {
private:
	vector<unique_ptr<Card>> cards;

public:
	// Constructor generates all 50 unique cards
	Deck() {

		const string values = "ABCDE";

		for (const string& suit : planets) {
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

	// Recycle discarded cards when the deck is empty
	void recycle(vector<unique_ptr<Card>>& discardPile) {

		// Only recycle when necessary
		if (!empty() || discardPile.empty()) {
			return;
		}

		// Transfer discarded cards back into the deck
		cards.swap(discardPile);

		// Shuffle the recycled cards
		shuffle();

		cout << "Deck empty. Recycled and shuffled "
			<< cards.size() << " cards." << endl;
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

	// Return the player's current score
	int getScore() const {
		return score;
	}

	// Award one point to the player
	void addPoint() {
		++score;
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

	// Return the number of cards in the player's hand
	size_t handSize() const {
		return hand.size();
	}

	// Remove a selected card and transfer ownership
	unique_ptr<Card> playCard(size_t index) {

		auto card = std::move(hand.at(index));

		hand.erase(hand.begin() + index);

		return card;
	}

	// Select a card using a rule-based AI strategy
	size_t chooseCard(int round) const {

		// Prevent selection from an empty hand
		if (hand.empty()) {
			throw logic_error("Cannot choose from an empty hand");
		}

		// Avoid cards that automatically lose
		const char risky = (round % 2 == 1) ? 'A' : 'E';

		size_t best = 0;

		// Examine every card in the hand
		for (size_t i = 0; i < hand.size(); ++i) {

			// Skip risky cards
			if (hand[i]->getValue() == risky) {
				continue;
			}

			// Select the highest-ranked safe card
			if (hand[best]->getValue() == risky ||
				hand[i]->rank() > hand[best]->rank()) {

				best = i;
			}
		}

		return best;
	}

};

// Stage 1: Adjust card values based on the round number
bool applyStage1(int round, int& humanRank, int& computerRank,
	Player& human, Player& computer) {

	// Odd rounds decrease values, even rounds increase values
	const int change = (round % 2 == 1) ? -1 : 1;

	humanRank += change;
	computerRank += change;

	// Check whether either card is outside the valid range
	const bool humanOut = humanRank < 1 || humanRank > 5;
	const bool computerOut = computerRank < 1 || computerRank > 5;

	// Both players are outside the valid range
	if (humanOut && computerOut) {
		cout << "Stage 1 draw. No points." << endl;
	}

	// Human automatically loses
	else if (humanOut) {
		computer.addPoint();
		cout << "Computer wins Stage 1. +1 point." << endl;
	}

	// Computer automatically loses
	else if (computerOut) {
		human.addPoint();
		cout << "Human wins Stage 1. +1 point." << endl;
	}

	// Both cards remain valid
	else {
		return false;
	}

	return true;
}

// Find the position of a planet in the circular order
int planetIndex(const string& suit) {

	for (int i = 0; i < 5; ++i) {

		if (planets[i] == suit) {
			return i;
		}
	}

	throw invalid_argument("Unknown planet");
}

// Stage 2: Compare planetary relationships
void applyStage2(const Card& humanCard,
	const Card& computerCard,
	int& humanRank,
	int& computerRank) {

	// Find each planet's position
	int h = planetIndex(humanCard.getSuit());
	int c = planetIndex(computerCard.getSuit());

	// Calculate the circular distance between planets
	int gap = (c - h + 5) % 5;

	// Identical planets receive no bonus
	if (gap == 0) {
		cout << "Same planet. No bonus." << endl;
		return;
	}

	// Determine the winner and bonus
	bool humanWins = gap <= 2;
	int bonus = humanWins ? gap : 5 - gap;

	// Apply the bonus to the winning card
	if (humanWins) {
		humanRank += bonus;
	}
	else {
		computerRank += bonus;
	}

	// Display the planetary outcome
	cout << (humanWins ? "Human" : "Computer")
		<< (bonus == 1 ? " narrow win (+1)"
			: " decisive win (+2)")
		<< endl;
}

// Stage 3: Determine the final winner of the round
void applyStage3(int round, int humanRank, int computerRank,
	const Card& humanCard, const Card& computerCard,
	Player& human, Player& computer) {

	// Compare the adjusted card ranks
	bool humanWins = humanRank > computerRank;

	// Check whether both ranks are equal
	if (humanRank == computerRank) {

		// Equal ranks and identical charges
		if (humanCard.isPositive() == computerCard.isPositive()) {

			human.addPoint();
			computer.addPoint();

			cout << "Stage 3 draw. Both players gain 1 point."
				<< endl;

			return;
		}

		// Positive wins even rounds
		// Negative wins odd rounds
		const bool positiveWins = (round % 2 == 0);

		humanWins = (humanCard.isPositive() == positiveWins);

		cout << (positiveWins ? "Positive" : "Negative")
			<< " charge wins the tie." << endl;
	}

	// Award a point to the winner
	if (humanWins) {

		human.addPoint();

		cout << "Human wins the round. +1 point." << endl;
	}
	else {

		computer.addPoint();

		cout << "Computer wins the round. +1 point." << endl;
	}
}

void play_game(Deck& deck) {

	// Create both players
	Player human("Human");
	Player computer("Computer");

	// Deal five cards to each player
	for (int i = 0; i < 5; ++i) {
		human.drawCard(deck);
		computer.drawCard(deck);
	}

	// Store cards that have already been played
	vector<unique_ptr<Card>> discardPile;

	// Define the winning score
	const int winningScore = 10;

	// Continue until either player reaches the winning score
	for (int round = 1;
		human.getScore() < winningScore &&
		computer.getScore() < winningScore;
		++round) {

		cout << "\nRound " << round << endl;

		// Display current scores and hand sizes
		human.showStatus();
		computer.showStatus();

		// Display the human player's cards
		human.showHand();

		// Computer selects its card before human input
		const size_t computerChoice = computer.chooseCard(round);

		// Allow the human player to select a card
		string input;

		while (human.handSize() > 0) {

			cout << "Choose a card (1-"
				<< human.handSize() << "): ";

			if (!getline(cin, input)) {
				cout << "Input closed." << endl;
				return;
			}

			istringstream line(input);
			int choice;
			char extra;

			// Validate the player's input
			if (!(line >> choice) || (line >> extra) ||
				choice < 1 ||
				static_cast<size_t>(choice) > human.handSize()) {

				cout << "Invalid choice. Try again." << endl;
				continue;
			}

			// Convert the player's choice to a vector index
			auto played = human.playCard(choice - 1);

			// Display the selected card
			cout << "You played: "
				<< played->getValue()
				<< " of " << played->getSuit()
				<< (played->isPositive() ? " (+)" : " (-)")
				<< endl;

			// Remove and reveal the computer's selected card
			auto computerCard = computer.playCard(computerChoice);

			cout << "Computer played: "
				<< computerCard->getValue()
				<< " of " << computerCard->getSuit()
				<< (computerCard->isPositive() ? " (+)" : " (-)")
				<< endl;

			// Store numerical values without changing the original cards
			int humanRank = played->rank();
			int computerRank = computerCard->rank();

			// Apply Stage 1 rules
			bool roundOver = applyStage1(
				round, humanRank, computerRank, human, computer
			);

			// Continue if neither player automatically loses
			if (!roundOver) {

				// Display Stage 1 results
				cout << "Adjusted ranks: Human " << humanRank
					<< ", Computer " << computerRank << endl;

				// Apply Stage 2 planetary relationships
				applyStage2(*played, *computerCard,
					humanRank, computerRank);

				// Display updated ranks
				cout << "After Stage 2: Human " << humanRank
					<< ", Computer " << computerRank << endl;

				// Apply Stage 3 and determine the round winner
				applyStage3(
					round,
					humanRank,
					computerRank,
					*played,
					*computerCard,
					human,
					computer
				);
			}

			// Transfer played cards into the discard pile
			discardPile.push_back(std::move(played));
			discardPile.push_back(std::move(computerCard));

			// Draw replacement cards
			human.drawCard(deck);
			computer.drawCard(deck);

			// Recycle discarded cards if the deck is exhausted
			deck.recycle(discardPile);

			// Display updated scores and hand sizes
			human.showStatus();
			computer.showStatus();

			// Display deck and discard pile sizes
			cout << "Deck: " << deck.remaining()
				<< " | Discard pile: "
				<< discardPile.size() << endl;

			// Exit the input validation loop
			break;

		} // End of input validation loop

	} // End of round loop

// Display the final scoreboard
	cout << "\n=== FINAL SCORE ===" << endl;

	cout << "Human: "
		<< human.getScore() << endl;

	cout << "Computer: "
		<< computer.getScore() << endl;

	// Determine the overall winner
	if (human.getScore() == computer.getScore()) {

		cout << "The game ends in a draw!" << endl;
	}
	else if (human.getScore() > computer.getScore()) {

		cout << "You win the game!" << endl;
	}
	else {

		cout << "Computer wins the game!" << endl;
	}

} // End of play_game

// Display the game instructions
void showInstructions() {
	cout << "\n=== HOW TO PLAY ===\n"
		<< "Choose a card by typing its number (1-5).\n"
		<< "A to E are worth 1 to 5. Odd rounds subtract 1 from both ranks.\n"
		<< "Even rounds add 1. Going outside 1-5 loses the round.\n"
		<< "If both go out, nobody scores.\n"
		<< "Planet order: Mercury, Venus, Mars, Jupiter, Saturn, then Mercury.\n"
		<< "Beat the next planet for +1 rank or the second next for +2.\n"
		<< "The higher final rank wins a point. On a tie, negative wins\n"
		<< "odd rounds and positive wins even rounds. Matching charges\n"
		<< "on tied ranks give both players a point.\n"
		<< "First to 10 wins. Reaching 10 together is a draw.\n";
}

int main() {
	bool played = false;
	string choice;

	// Display the menu until the user exits
	while (true) {

		cout << "\n=== FLUX CARDS ===\n"
			<< (played ? "1. Play again\n" : "1. Start game\n")
			<< "2. How to play\n"
			<< "3. Exit\n"
			<< "Choose an option (1-3): ";

		// Exit safely if input closes or option 3 is selected
		if (!getline(cin, choice) || choice == "3") {
			break;
		}

		// Display instructions
		if (choice == "2") {
			showInstructions();
		}

		// Start a new game with a fresh deck
		else if (choice == "1") {
			Deck deck;
			deck.shuffle();
			play_game(deck);

			if (!cin) break;

			played = true;
		}

		// Reject invalid menu options
		else {
			cout << "Invalid option. Enter 1, 2 or 3.\n";
		}
	}

	cout << "Thanks for playing!\n";
	return 0;
}