#include "Card.hpp"
#include "engine/renderer.hpp"
#include "game_parameters.hpp"
#include <algorithm>
#include <cstdlib>

// Keep these rows in RuneId order. Spike counts go top, right, bottom, left.
// Two strong sides next to each other make a good corner rune.
const Rune RuneCatalogue::runes[RuneCount] = {
    {"Egg", "egg.png", {0, 0, 0, 0}, false, Ability::None, "Evolution",
     "Egg hatches into Hydra after two turns, counting the turn you play it. Hydra then attacks.", Hydra},
    {"Hydra", "Hydra.png", {4, 1, 3, 3}, true},
    {"Dwarf Worker", "DwarfWorker.png", {3, 1, 2, 0}, false, Ability::None, "Evolution",
     "Becomes Dwarf Boss after two turns, counting the turn you play it. Dwarf Boss then attacks.", DwarfBoss},
    {"Dwarf Boss", "Dwarfboss.png", {4, 2, 4, 2}},
    {"Crystal Golem", "Crystalgolem.png", {4, 0, 1, 1}, false, Ability::Pierce, "Pierce",
     "Can hit an enemy two squares away if there is a rune between them."},
    {"Assassin Master", "Assassinmaster.png", {1, 0, 3, 3}, false, Ability::Pierce, "Pierce",
     "Can hit an enemy two squares away if there is a rune between them."},
    {"Old Wizard", "oldwizard.png", {0, 4, 0, 4}},
    {"Evil Goblin", "Evilgoblin.png", {2, 3, 2, 2}},
    {"Guy With Spear", "Spearguy.png", {2, 2, 1, 1}, false, Ability::Pierce, "Pierce",
     "Can hit an enemy two squares away if there is a rune between them."},
    {"The Glutton", "Glutton.png", {5, 3, 3, 0}, false, Ability::DestroyBeaten, "Devour",
     "Removes any enemy it beats from the board."},
    {"Rat", "Rat.png", {1, 1, 1, 1}, false, Ability::None, "Evolution",
     "Becomes Rat King after two turns, counting the turn you play it. Rat King then attacks and spawns a Rat Summon.", RatKing},
    {"Hunky Elf", "Hunkygnome.png", {1, 1, 4, 4}},
    {"Hungry Elf", "Hungryelf.png", {1, 3, 4, 1}},
    {"Person", "Person.png", {1, 2, 1, 1}, false, Ability::None, "Evolution",
     "Becomes Better Person after two turns, counting the turn you play it. Better Person then attacks.", BetterPerson},
    {"Better Person", "BetterPerson.png", {2, 3, 2, 1}},
    {"Generic Knight", "GenericKnight.png", {4, 0, 3, 1}},
    {"Shield Knight", "ShieldKnight.png", {3, 0, 2, 0}, false, Ability::Shield, "Shield",
     "Its shield blocks the first hit that would defeat it. The shield then breaks."},
    {"Lych", "LichKing.png", {0, 0, 3, 3}, false, Ability::UndeadPower, "Undead Power",
     "Gets one extra spike on every side each time a rune is removed from the board."},
    {"Rat King", "Ratking.png", {1, 2, 3, 4}, false, Ability::SpawnRat, "Summon Rat",
     "After attacking, summons a Rat on a random empty square. The summoned Rat attacks too."},
    {"Monk", "Monk.png", {0, 0, 0, 0}, true, Ability::Convert, "Convert",
     "When played, checks top, right, bottom, then left. Skips Hay Bales and beats the first enemy it finds regardless of spikes. A shield can block the hit."},
    {"Rat Summon", "Rat.png", {1, 1, 1, 1}},
    {"John", "John.png", {2, 2, 1, 1}, false, Ability::None, "Buddy",
     "Doubles its starting spikes while Craig is anywhere on the board on the same team."},
    {"Craig", "Craig.png", {1, 1, 2, 2}, false, Ability::None, "Buddy",
     "Doubles its starting spikes while John is anywhere on the board on the same team."},
    {"Farmer", "Farmer.png", {2, 0, 0, 0}, false, Ability::FarmersWit, "Farmer's Wit",
     "After attacking, puts a Hay Bale on a random empty square. Becomes Wealthy Farmer after two turns, counting the turn you play it.", WealthyFarmer},
    {"Wealthy Farmer", "Wealthyfarmer.png", {3, 0, 1, 1}, false, Ability::None, "Farmer's Wit",
     "When Farmer evolves, it moves to the Hay Bale it made if the bale is still on its team. It then attacks from wherever it ends up."},
    {"Hay Bale", "Haybale.png", {0, 0, 0, 0}, false, Ability::None, "",
     "Counts as one point for its team. Only Farmer and Wealthy Farmer can capture it. Destruction abilities can remove it."},
    {"Druid", "Druid.png", {0, 2, 0, 1}, false, Ability::Freebie, "Freebie",
     "After playing Druid, you can play another rune this turn if you have a card and an open square."},
    {"Fine Swine", "Fineswine.png", {4, 3, 0, 0}},
    {"Withered Man", "Witheredman.png", {3, 0, 0, 3}, false, Ability::Destruction, "Destruction",
     "If defeated, it is removed from the board."},
    {"Cleric", "Cleric.png", {0, 1, 0, 1}, false, Ability::Inspire, "Inspire",
     "When played, checks above, right, below, then left for an ally. The first ally it finds attacks after Cleric finishes its own attack."},
    {"Vampire", "Vampire.png", {1, 1, 1, 1}, true, Ability::StealBuffs, "Steal Buffs",
     "On placement, steals added spikes from every other rune, including allies. The stolen spikes stay on the same sides."},
    {"Stinky Man", "Stinkyman.png", {1, 1, 1, 1}, false, Ability::Stink, "Stink",
     "Before attacking, lowers every side by one spike on all runes next to it, including allies."},
    {"Death", "Death.png", {2, 1, 1, 3}, true, Ability::Doom, "DOOM",
     "While Death is on the board, every defeated rune is removed. Death follows the same rule."},
    {"Black Smith", "Blacksmith.png", {1, 2, 0, 3}, false, Ability::Empower, "Empower",
     "When played, looks for an ally above, to the right, below, then to the left. Gives the first ally one spike on every side. If none are next to it, it buffs itself."},
    {"The Lord", "Thelord.png", {4, 3, 4, 3}, true},
    {"Skeleton", "Skeleton.png", {2, 2, 2, 2}},
    {"Demon Overlord", "Demonoverlord.png", {2, 2, 3, 2}, true, Ability::DemonMight, "Demon Might",
     "When played, checks top, right, bottom, then left. Destroys the first enemy it finds regardless of spikes. A shield can block the hit."}
};

bool RuneCatalogue::CanStartInHand(int id)
{
    if (id < 0 || id >= RuneCount || id == HayBale || id == RatSummon)
        return false;
    // Evolved forms only appear after another rune changes into them.
    for (const Rune& rune : runes)
        if (rune.evolvesInto == id)
            return false;
    return true;
}

std::vector<int> RuneCatalogue::StartingRuneIds()
{
    std::vector<int> ids;
    for (int id = 0; id < RuneCount; ++id)
        if (CanStartInHand(id))
            ids.push_back(id);
    return ids;
}

Card::Card(int type, Player owner)
{
    runeId = type;
    team = owner;
    shield = Details().ability == Ability::Shield;
    for (Side side : {Top, Right, Bottom, Left})
        baseSpikes[side] = Details().spikes[side];
}

const Rune& Card::Details() const
{
    return RuneCatalogue::runes[runeId];
}

std::string Card::StatusText() const
{
    std::string status;
    if (shield)
        status = "Shield active";
    if (paired)
        status = "Buddy paired";
    bool hasBuff = false;
    bool hasDebuff = false;
    for (int added : addedSpikes)
    {
        if (added > 0)
            hasBuff = true;
        else if (added < 0)
            hasDebuff = true;
    }
    if (hasBuff)
        status += status.empty() ? "Buffed" : "   Buffed";
    if (hasDebuff)
        status += status.empty() ? "Debuffed" : "   Debuffed";
    return status;
}

int Card::BaseSpikes(Side side) const
{
    int base = baseSpikes[side];
    if (paired)
        base *= 2;
    return base;
}

int Card::SpikeTotal(Side side) const
{
    return BaseSpikes(side) + addedSpikes[side];
}

int Card::Spikes(Side side) const
{
    // Purple spikes can show a negative value on screen. An attack treats it as zero.
    return std::clamp(SpikeTotal(side), 0, Parameters::max_spikes);
}

void Card::AdjustEachEdge(int amount)
{
    for (int& added : addedSpikes)
        added += amount;
}

bool Card::TakeBuffsFrom(Card& other)
{
    bool tookBuff = false;
    for (Side side : {Top, Right, Bottom, Left})
    {
        if (other.addedSpikes[side] > 0)
        {
            addedSpikes[side] += other.addedSpikes[side];
            other.addedSpikes[side] = 0;
            tookBuff = true;
        }
    }
    return tookBuff;
}

void Card::DrawRune(const sf::Texture& artwork, const sf::Texture& stone, bool selected) const
{
    sf::Color spikes(118, 197, 255);
    sf::Color fill(40, 90, 130);
    if (team == Red)
    {
        spikes = sf::Color(255, 150, 134);
        fill = sf::Color(130, 60, 60);
    }
    // Draw the spikes first so the stone covers their bases. Use a solid fill if the frame is missing.
    DrawSpikes(spikes);
    if (stone.getSize().x > 0)
        DrawImage(stone, bounds);
    else
        Draw(fill);
    // Lighten the stone when selected. Draw the picture on top to keep its colours.
    if (selected)
        Draw(sf::Color(255, 255, 255, 65));
    // The team's transparent PNGs share the same canvas as the frames.
    DrawImage(artwork, bounds);
}

int Card::SpawnRune() const
{
    Ability ability = Details().ability;
    if (ability == Ability::SpawnRat)
        return RatSummon;
    if (ability == Ability::FarmersWit)
        return HayBale;
    return -1;
}

void Card::OnBeat(Card& beaten) const
{
    if (Details().ability == Ability::DestroyBeaten)
        beaten.destroyed = true;
}

void Card::OnBeaten(Card& beaten) const
{
    Ability ability = Details().ability;
    if (ability == Ability::Doom ||
        (ability == Ability::Destruction && cardNumber == beaten.cardNumber))
        beaten.destroyed = true;
}

void Card::OnTurnEnded()
{
    if (Details().evolvesInto >= 0)
        ++turnEnds;
}

bool Card::EvolveIfReady()
{
    const Rune& previous = Details();
    int nextRune = previous.evolvesInto;
    if (nextRune < 0 || turnEnds < 2)
        return false;

    // Treat the new spikes as buffs so Vampire can steal them later.
    const Rune& next = RuneCatalogue::runes[nextRune];
    for (Side side : {Top, Right, Bottom, Left})
        addedSpikes[side] += next.spikes[side] - previous.spikes[side];
    runeId = nextRune;
    turnEnds = 0;
    return true;
}

void Card::DrawSpikes(sf::Color color) const
{
    float x = bounds.left;
    float y = bounds.top;
    float size = bounds.width;
    float scale = size / Parameters::spike_reference_size;
    DrawEdge(Top, x + 10 * scale, y, 0, color);
    DrawEdge(Right, x + size, y + 17 * scale, 90, color);
    DrawEdge(Bottom, x + 17 * scale, y + size, 180, color);
    DrawEdge(Left, x, y + 10 * scale, 270, color);
}

void Card::DrawEdge(Side side, float x, float y,
                    int angle, sf::Color color) const
{
    int total = SpikeTotal(side);
    int count = std::min(std::abs(total), Parameters::max_spikes);
    if (count == 0)
        return;

    int base = BaseSpikes(side);
    float scale = bounds.width / Parameters::spike_reference_size;
    sf::ConvexShape spike(3);
    spike.setPoint(0, {-6.5f, 0});
    spike.setPoint(1, {0, -Parameters::card_spike_depth});
    spike.setPoint(2, {6.5f, 0});
    spike.setRotation(float(angle));
    spike.setScale(scale, scale);
    // Purple spikes show how far an edge is below zero.
    spike.setFillColor(total < 0 ? sf::Color(184, 120, 235) : color);

    // Start closer to the middle of the edge when there are fewer spikes to draw.
    int firstSlot = (Parameters::max_spikes - count) / 2;
    for (int i = 0; i < count; ++i)
    {
        // Any spikes beyond the rune's base strength come from buffs.
        if (total > 0 && i == base)
            spike.setFillColor(sf::Color(105, 221, 126));
        float offset = (firstSlot + i) * 14.f * scale;
        if (angle == 0 || angle == 180)
            spike.setPosition(x + offset, y);
        else
            spike.setPosition(x, y + offset);
        Renderer::queue(spike);
    }
}
