#include "scenes.hpp"
#include "game/Game1.hpp"
#include "engine/renderer.hpp"
#include <algorithm>

namespace
{
    // Start a little higher than the board screen to fit two full hands below the catalogue.
    const float headerTop = Parameters::panel_padding;
    const float catalogueTop = headerTop + Parameters::label_height + Parameters::panel_gap;
    const float infoLeft = Parameters::screen_width - Parameters::screen_margin - Parameters::info_width;
    const sf::FloatRect infoArea(infoLeft, catalogueTop, Parameters::info_width, Parameters::info_height);
    const sf::FloatRect menuButton(infoLeft, headerTop, Parameters::info_width, Parameters::label_height);
    const float draftWidth = infoLeft - Parameters::screen_margin - Parameters::panel_gap;
    const float blueHandTop = Parameters::hand_top - Parameters::card_size - Parameters::card_gap;
}

void DraftScene::load()
{
    choices.clear();
    const std::vector<int> runeIds = RuneCatalogue::StartingRuneIds();
    if (runeIds.empty())
        return;

    // Keep the other runes in place when a choice disappears.
    const int columns = 8;
    const int count = static_cast<int>(runeIds.size());
    const int rows = (count + columns - 1) / columns;
    const float spacing = std::min(draftWidth / columns, Parameters::info_height / rows);
    const float size = spacing - 2 * Parameters::panel_gap;
    const float left = Parameters::screen_margin + (draftWidth - columns * spacing) / 2 + Parameters::panel_gap;
    const float top = catalogueTop + Parameters::panel_gap;
    for (int slot = 0; slot < count; ++slot)
    {
        float x = left + (slot % columns) * spacing;
        float y = top + (slot / columns) * spacing;
        choices.push_back({runeIds[slot], {x, y, size, size}});
    }
}

int DraftScene::CatalogueRuneAt(sf::Vector2f point) const
{
    for (const Choice& choice : choices)
        if (choice.box.contains(point) && game.CanPickDraftRune(choice.runeId))
            return choice.runeId;
    return -1;
}

void DraftScene::click(sf::Vector2f mouse)
{
    if (menuButton.contains(mouse))
    {
        game.OpenMenu();
        return;
    }
    int id = CatalogueRuneAt(mouse);
    if (id >= 0)
        game.DraftCard(id);
}

void DraftScene::right_click()
{
    game.OpenMenu();
}

void DraftScene::render()
{
    draw_background();
    const float headerWidth = (draftWidth - 2 * Parameters::panel_gap) / 3;
    sf::FloatRect header(Parameters::screen_margin, headerTop, headerWidth, Parameters::label_height);
    game.DrawLabel(game.TeamName(game.turn) + " picks", header);
    for (Player team : {Blue, Red})
    {
        header.left += header.width + Parameters::panel_gap;
        std::string picks = std::to_string(game.hands[team].size()) + "/" + std::to_string(Parameters::hand_size);
        std::string legendary = std::to_string(game.LegendaryCount(team)) + "/" +
                                std::to_string(Parameters::legendary_limit);
        game.DrawLabel(game.TeamName(team) + "  " + picks + "   Legendary  " + legendary,
                       header, Parameters::small_text_size);
    }
    sf::RenderWindow& window = Renderer::get_window();
    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    game.DrawButton("Menu", menuButton, mouse);
    for (const Choice& choice : choices)
    {
        if (!game.CanPickDraftRune(choice.runeId))
            continue;
        // Show the frames and spikes in the colour of the team making this pick.
        Card preview(choice.runeId, game.turn);
        preview.bounds = choice.box;
        preview.DrawRune(game.runeArt[choice.runeId], game.teamStone[game.turn], false);
    }
    int id = CatalogueRuneAt(mouse);
    int blueIndex = game.HandCardAt(Blue, mouse, blueHandTop);
    int redIndex = game.HandCardAt(Red, mouse);
    if (id >= 0)
    {
        Card preview(id, game.turn);
        game.DrawRuneInfo(&preview, infoArea);
    }
    else if (blueIndex >= 0)
        game.DrawRuneInfo(&game.hands[Blue][blueIndex], infoArea);
    else if (redIndex >= 0)
        game.DrawRuneInfo(&game.hands[Red][redIndex], infoArea);
    else
        game.DrawRuneInfo(nullptr, infoArea);

    std::vector<const Card*> drawList;
    game.AddHandToDrawList(Blue, drawList, blueHandTop);
    game.AddHandToDrawList(Red, drawList);
    // Picking is done from the grid above these two hands.
    game.DrawCards(drawList, nullptr);
}

