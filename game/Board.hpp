#pragma once

#include "Card.hpp"
#include "game_parameters.hpp"
#include <vector>

enum class AttackResult { None, ShieldBroken, RunesBeaten };
enum class DefeatResult { None, Captured, Destroyed };

// Keeps the nine board squares and runs fights between the runes on them.
class Board
{
public:
    Board(float centerX, float centerY);

    // Get the rectangle for one square. Drawing and mouse clicks use the same rectangle.
    sf::FloatRect Square(int row, int col) const;

    // x is the column and y is the row. A click outside the squares gives (-1, -1).
    sf::Vector2i SquareAt(sf::Vector2f mouse) const;

    // Draw empty tiles here. Add the runes to the same draw list as the hands.
    void Draw(std::vector<const Card*>& drawList, const sf::Texture& neutralStone);

    Card& At(int row, int col);

    void Clear();
    bool Full() const;

    // Count the occupied squares owned by this team. Captured runes count for their new team.
    int Score(Player player) const;

    // Give the rune a number it keeps even if it changes team or evolves.
    int Place(const Card& card, int row, int col);

    // Find the actual board card by placement number. Return nullptr if the card is gone.
    Card* FindCard(int number);

    // A summon picks from these squares. x is the column and y is the row.
    std::vector<sf::Vector2i> OpenSquares() const;

    // Save the beaten runes so they can all change together in the next step.
    AttackResult Attack(int number, bool justPlaced = false);
    bool WeakenNeighbours(int number);
    int FirstAlly(int number);
    bool TakeBuffs(int number);

    // Let every rune react before removing or capturing any beaten rune.
    // Tell the game if anything was destroyed so it can play the right sound.
    DefeatResult ResolveBeaten();

    // Runes that can evolve count both players' turns.
    void OnTurnEnded();

    // Evolve all ready runes and give their card numbers back in attack order.
    // Fill in how many Hay Bales were replaced so the game can play the removal sound.
    std::vector<int> EvolveReadyCards(int& replacedBales);

private:
    sf::Vector2f center;
    Card cards[Parameters::board_size][Parameters::board_size];
    // Keep counting after a rune is removed so two runes never share a number.
    int lastCardNumber = 0;
    // Remember the attacker and its team. The defeated squares stay here until ResolveBeaten runs.
    int attackingCard = 0;
    Player attackingTeam = Blue;
    std::vector<sf::Vector2i> beaten;

    // Return (-1, -1) if we can't find the rune. Zero is the number used for empty squares.
    sf::Vector2i FindCardSquare(int number) const;
    Card* CardInSquare(sf::Vector2i square);
    void RefreshBuddies();
    bool ReplaceHayBale(Card& farmer);
    void GiveRemovalBuffs(int removed);
};
