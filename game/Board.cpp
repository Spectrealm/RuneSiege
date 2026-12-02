#include "Board.hpp"
#include <algorithm>

namespace
{
    const sf::Vector2i directions[] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
    const Side facingSide[] = {Bottom, Left, Top, Right};
}

Board::Board(float centerX, float centerY) : center(centerX, centerY)
{
}

sf::FloatRect Board::Square(int row, int col) const
{
    // Centre the whole grid, then move to the requested row and column.
    float size = Parameters::card_size;
    float gap = Parameters::card_gap;
    float total = Parameters::board_grid_size;
    float left = center.x - total / 2;
    float top = center.y - total / 2;
    return {left + col * (size + gap), top + row * (size + gap), size, size};
}

sf::Vector2i Board::SquareAt(sf::Vector2f mouse) const
{
    for (int row = 0; row < Parameters::board_size; ++row)
    {
        for (int col = 0; col < Parameters::board_size; ++col)
        {
            if (Square(row, col).contains(mouse))
                return {col, row};
        }
    }
    return {-1, -1};
}

void Board::Draw(std::vector<const Card*>& drawList, const sf::Texture& neutralStone)
{
    // Draw empty stones now. Add occupied squares to the same card list as the hand.
    for (int row = 0; row < Parameters::board_size; ++row)
    {
        for (int col = 0; col < Parameters::board_size; ++col)
        {
            Card& card = cards[row][col];
            card.bounds = Square(row, col);
            if (card.cardNumber == 0)
            {
                if (neutralStone.getSize().x > 0)
                    card.DrawImage(neutralStone, card.bounds);
                else
                    card.Draw(sf::Color(40, 50, 64));
            }
            else
                drawList.push_back(&card);
        }
    }
}

Card& Board::At(int row, int col)
{
    return cards[row][col];
}

void Board::Clear()
{
    for (auto& row : cards)
        for (Card& card : row)
            card = Card{};
    lastCardNumber = 0;
    attackingCard = 0;
    beaten.clear();
}

bool Board::Full() const
{
    for (const auto& row : cards)
        for (const Card& card : row)
            if (card.cardNumber == 0)
                return false;
    return true;
}

int Board::Score(Player player) const
{
    int score = 0;
    for (const auto& row : cards)
        for (const Card& card : row)
            if (card.cardNumber != 0 && card.team == player)
                ++score;
    return score;
}

int Board::Place(const Card& card, int row, int col)
{
    // Give each played card its own number so a waiting ability can find it later.
    cards[row][col] = card;
    ++lastCardNumber;
    cards[row][col].cardNumber = lastCardNumber;
    RefreshBuddies();
    return lastCardNumber;
}

Card* Board::FindCard(int number)
{
    sf::Vector2i square = FindCardSquare(number);
    if (square.x < 0)
        return nullptr;
    return &cards[square.y][square.x];
}

std::vector<sf::Vector2i> Board::OpenSquares() const
{
    std::vector<sf::Vector2i> open;
    for (int row = 0; row < Parameters::board_size; ++row)
        for (int col = 0; col < Parameters::board_size; ++col)
            if (cards[row][col].cardNumber == 0)
                open.push_back({col, row});
    return open;
}

AttackResult Board::Attack(int number, bool justPlaced)
{
    beaten.clear();
    sf::Vector2i square = FindCardSquare(number);
    if (square.x < 0)
        return AttackResult::None;

    const Card& card = cards[square.y][square.x];
    attackingCard = card.cardNumber;
    attackingTeam = card.team;

    const Ability ability = card.Details().ability;
    bool firstHitWins = justPlaced && (ability == Ability::Convert || ability == Ability::DemonMight);
    const bool canAttackHayBales = card.runeId == Farmer || card.runeId == WealthyFarmer ||
                                  ability == Ability::DestroyBeaten;
    bool shieldBroken = false;
    // Check one direction at a time. Save any beaten runes so they can change together later.
    for (Side side : {Top, Right, Bottom, Left})
    {
        int squaresToCheck = 1;
        if (ability == Ability::Pierce && CardInSquare(square + directions[side]))
            squaresToCheck = 2;

        for (int distance = 1; distance <= squaresToCheck; ++distance)
        {
            sf::Vector2i target = square + directions[side] * distance;
            Card* enemy = CardInSquare(target);
            if (!enemy || enemy->team == card.team)
                continue;
            const bool demonHit = firstHitWins && ability == Ability::DemonMight;
            // Most runes skip bales. Farmers can claim them, and Glutton or Demon Overlord can destroy them.
            if (enemy->runeId == HayBale && !canAttackHayBales && !demonHit)
                continue;

            const bool won = firstHitWins || card.Spikes(side) > enemy->Spikes(facingSide[side]);
            // Monk and Demon Overlord use up their special hit here, even if a shield blocks it.
            firstHitWins = false;
            if (!won)
                continue;
            if (enemy->shield)
            {
                enemy->shield = false;
                shieldBroken = true;
                continue;
            }
            if (demonHit)
                enemy->destroyed = true;
            beaten.push_back(target);
        }
    }
    if (!beaten.empty())
        return AttackResult::RunesBeaten;
    return shieldBroken ? AttackResult::ShieldBroken : AttackResult::None;
}

bool Board::WeakenNeighbours(int number)
{
    sf::Vector2i square = FindCardSquare(number);
    if (square.x < 0)
        return false;
    bool weakened = false;
    for (sf::Vector2i direction : directions)
    {
        Card* neighbour = CardInSquare(square + direction);
        if (neighbour)
        {
            neighbour->AdjustEachEdge(-1);
            weakened = true;
        }
    }
    return weakened;
}

int Board::FirstAlly(int number)
{
    sf::Vector2i square = FindCardSquare(number);
    if (square.x < 0)
        return 0;
    Player team = cards[square.y][square.x].team;
    for (sf::Vector2i direction : directions)
    {
        Card* ally = CardInSquare(square + direction);
        if (ally && ally->team == team)
            return ally->cardNumber;
    }
    return 0;
}

bool Board::TakeBuffs(int number)
{
    Card* vampire = FindCard(number);
    if (!vampire)
        return false;
    bool tookBuff = false;
    for (auto& row : cards)
        for (Card& card : row)
            if (card.cardNumber != 0 && card.cardNumber != number && vampire->TakeBuffsFrom(card))
                tookBuff = true;
    return tookBuff;
}

DefeatResult Board::ResolveBeaten()
{
    if (beaten.empty())
        return DefeatResult::None;

    // Give the attacker a chance to react first. Glutton marks every rune it beats for removal.
    Card* attacker = FindCard(attackingCard);
    if (attacker != nullptr)
        for (sf::Vector2i square : beaten)
            attacker->OnBeat(cards[square.y][square.x]);

    // Let all placed runes react while they are still in their squares. Death can react to its own defeat.
    for (auto& row : cards)
    {
        for (const Card& card : row)
        {
            if (card.cardNumber == 0)
                continue;
            for (sf::Vector2i square : beaten)
                card.OnBeaten(cards[square.y][square.x]);
        }
    }

    // Apply all the results together once the runes have reacted.
    int removed = 0;
    for (sf::Vector2i square : beaten)
    {
        Card& card = cards[square.y][square.x];
        if (card.destroyed)
        {
            card = Card{};
            ++removed;
        }
        else
            card.team = attackingTeam;
    }
    beaten.clear();
    GiveRemovalBuffs(removed);
    RefreshBuddies();
    if (removed > 0)
        return DefeatResult::Destroyed;
    return DefeatResult::Captured;
}

void Board::OnTurnEnded()
{
    for (auto& row : cards)
        for (Card& card : row)
            if (card.cardNumber != 0)
                card.OnTurnEnded();
}

std::vector<int> Board::EvolveReadyCards(int& replacedBales)
{
    replacedBales = 0;
    std::vector<int> evolved;
    for (auto& row : cards)
    {
        for (Card& card : row)
        {
            if (card.cardNumber != 0 && card.EvolveIfReady())
                evolved.push_back(card.cardNumber);
        }
    }

    // The lowest card number was placed first, so it attacks first after evolving.
    std::sort(evolved.begin(), evolved.end());
    for (int number : evolved)
    {
        Card& card = *FindCard(number);
        if (card.runeId == WealthyFarmer && ReplaceHayBale(card))
            ++replacedBales;
    }
    GiveRemovalBuffs(replacedBales);
    if (!evolved.empty())
        RefreshBuddies();
    return evolved;
}

bool Board::ReplaceHayBale(Card& farmer)
{
    for (auto& row : cards)
        for (Card& bale : row)
            if (bale.cardNumber != 0 && bale.runeId == HayBale &&
                bale.spawnedBy == farmer.cardNumber && bale.team == farmer.team)
            {
                bale = farmer;
                farmer = Card{};
                return true;
            }
    return false;
}

void Board::GiveRemovalBuffs(int removed)
{
    if (removed == 0)
        return;
    for (auto& row : cards)
        for (Card& card : row)
            if (card.cardNumber != 0 && card.Details().ability == Ability::UndeadPower)
                card.AdjustEachEdge(removed);
}

Card* Board::CardInSquare(sf::Vector2i square)
{
    if (square.x < 0 || square.y < 0 || square.x >= Parameters::board_size ||
        square.y >= Parameters::board_size)
        return nullptr;
    Card& card = cards[square.y][square.x];
    return card.cardNumber > 0 ? &card : nullptr;
}

void Board::RefreshBuddies()
{
    // Record which teams have John and Craig anywhere on the board.
    bool hasJohn[2]{};
    bool hasCraig[2]{};
    for (const auto& row : cards)
    {
        for (const Card& card : row)
        {
            if (card.cardNumber == 0)
                continue;
            if (card.runeId == John)
                hasJohn[card.team] = true;
            if (card.runeId == Craig)
                hasCraig[card.team] = true;
        }
    }

    // Recheck both cards after captures and removals so the bonus follows the current teams.
    for (auto& row : cards)
    {
        for (Card& card : row)
        {
            if (card.runeId == John)
                card.paired = hasCraig[card.team];
            if (card.runeId == Craig)
                card.paired = hasJohn[card.team];
        }
    }
}

sf::Vector2i Board::FindCardSquare(int number) const
{
    if (number == 0)
        return {-1, -1};

    for (int row = 0; row < Parameters::board_size; ++row)
    {
        for (int col = 0; col < Parameters::board_size; ++col)
        {
            if (cards[row][col].cardNumber == number)
                return {col, row};
        }
    }
    return {-1, -1};
}
