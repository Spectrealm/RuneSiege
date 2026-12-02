#pragma once

#include "views/Sprite.hpp"
#include <string>
#include <vector>

// Use Blue or Red to look up that team's hand and rune texture.
enum Player { Blue, Red };
// Keep the four sides in the same order for attacks and drawing.
enum Side { Top, Right, Bottom, Left };
// An ability tells the card how to respond to a particular game event.
enum class Ability
{
    None, Doom, SpawnRat, DestroyBeaten, Convert, Pierce, Inspire, Shield,
    Freebie, Empower, FarmersWit, Destruction, UndeadPower,
    Stink, DemonMight, StealBuffs
};
// Use the rune's ID to look up its starting stats and picture.
enum RuneId
{
    Egg, Hydra, DwarfWorker, DwarfBoss, CrystalGolem, AssassinMaster,
    OldWizard, EvilGoblin, GuyWithSpear, Glutton, Rat, HunkyElf,
    HungryElf, Person, BetterPerson, GenericKnight, ShieldKnight,
    Lych, RatKing, Monk, RatSummon, John, Craig, Farmer,
    WealthyFarmer, HayBale, Druid, FineSwine, WitheredMan, Cleric,
    Vampire, StinkyMan, Death, BlackSmith, TheLord, Skeleton, DemonOverlord,
    RuneCount
};

// These are the starting details shared by every copy of this rune.
struct Rune
{
    std::string name;
    const char* imageFile = "";
    int spikes[4];
    bool legendary = false;
    Ability ability = Ability::None;
    std::string abilityName; // Leave this empty for a rune with no named ability.
    std::string description = "When played, attacks enemy runes next to it. If it has more spikes on the side facing an enemy, it captures that rune.";
    int evolvesInto = -1; // The next rune, or -1 if this rune never evolves.
};

namespace RuneCatalogue
{
    extern const Rune runes[RuneCount];
    bool CanStartInHand(int id);
    std::vector<int> StartingRuneIds();
}

// Card inherits a rectangle and basic drawing from Sprite. It adds rune details, team and abilities.
class Card : public Sprite
{
public:
    int runeId = Egg; // Look up this card's details in the rune list.
    // A capture changes the team so the card takes on its new owner's colour.
    Player team = Blue;
    int cardNumber = 0; // Zero means this card has not entered the board.
    int turnEnds = 0;
    // Defeat abilities mark the card. Board removes it after all runes have reacted.
    bool destroyed = false;
    bool shield = false;
    bool paired = false;
    int spawnedBy = 0; // A Farmer's placement number lets it find its own Hay Bale.

    // Board uses a default card to represent an empty square. Its placement number starts at zero.
    Card() = default;

    Card(int type, Player owner);
    const Rune& Details() const;

    std::string StatusText() const;
    int Spikes(Side side) const;
    void AdjustEachEdge(int amount);
    bool TakeBuffsFrom(Card& other);

    // Draw the same layers for board, hand and draft cards using the supplied frame.
    void DrawRune(const sf::Texture& artwork, const sf::Texture& stone, bool selected) const;

    // Give the game the rune ID to summon after the attack. -1 means there is nothing to summon.
    int SpawnRune() const;

    // Only the attacker receives OnBeat, once for each enemy it defeated.
    // Glutton marks that enemy for removal so the board will destroy it when it applies the result.
    void OnBeat(Card& beaten) const;

    // Every card on the board receives OnBeaten for each defeated card.
    // Death marks the defeated card for removal, including itself when it loses.
    void OnBeaten(Card& beaten) const;

    // Count both players' turns. Egg counts the turn it was played and the following turn.
    void OnTurnEnded();

    // After two turn ends, swap in the new rune type. Keep the card's team and board number.
    bool EvolveIfReady();

private:
    int baseSpikes[4]{};  // The rune's starting spikes, clockwise from the top.
    int addedSpikes[4]{}; // Positive values are buffs. Negative values are debuffs.
    int BaseSpikes(Side side) const;
    int SpikeTotal(Side side) const;

    // Pass each side's starting point and rotation to DrawEdge.
    // The four rotations point the spikes away from the centre of the card.
    void DrawSpikes(sf::Color color) const;

    // Build one triangular spike shape and reuse it at each position along the edge.
    // The angle decides whether the positions move horizontally or vertically.
    void DrawEdge(Side side, float x, float y,
                        int angle, sf::Color color) const;
};
