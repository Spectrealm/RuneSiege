#include "game/Game1.hpp"
#include "engine/renderer.hpp"
#include <sstream>

// Centre all the cards in the hand, including the gaps between them.
sf::FloatRect Game1::HandBox(Player team, int index, float top) const
{
    float size = Parameters::card_size;
    float spacing = size + Parameters::card_gap;
    float total = size + (int(hands[team].size()) - 1) * spacing;
    return {(Parameters::screen_width - total) / 2 + index * spacing, top,
            size, size};
}

// Check the boxes we drew. -1 means the mouse missed the hand.
int Game1::HandCardAt(Player team, sf::Vector2f mouse, float top) const
{
    for (int index = 0; index < int(hands[team].size()); ++index)
        if (HandBox(team, index, top).contains(mouse))
            return index;
    return -1;
}

void Game1::AddHandToDrawList(Player team, std::vector<const Card*>& drawList, float top)
{
    for (int index = 0; index < int(hands[team].size()); ++index)
    {
        Card& card = hands[team][index];
        card.bounds = HandBox(team, index, top);
        drawList.push_back(&card);
    }
}

// Draw the runes in order. Lighten the one the player picked.
void Game1::DrawCards(const std::vector<const Card*>& drawList, const Card* selectedCard)
{
    for (const Card* card : drawList)
        card->DrawRune(runeArt[card->runeId], teamStone[card->team], card == selectedCard);
}

// Draft puts the name inside the panel. The board gives it a box of its own.
void Game1::DrawRuneInfo(const Card* card, sf::FloatRect panel, sf::FloatRect heading)
{
    DrawPanel(panel);
    float descriptionTop = panel.top + Parameters::panel_padding;
    if (heading.width > 0)
        DrawPanel(heading);
    else
    {
        heading = {panel.left, descriptionTop, panel.width, Parameters::label_height};
        descriptionTop += heading.height;
    }

    if (card == nullptr)
    {
        CenteredText("Hover over a rune", panel, Parameters::label_text_size);
        return;
    }

    const Rune& rune = card->Details();
    std::string title = rune.name;
    if (rune.legendary)
        title += " (Legendary)";
    if (!rune.abilityName.empty())
        title += " - " + rune.abilityName;
    CenteredText(title, heading, Parameters::heading_text_size);

    sf::FloatRect row(panel.left, descriptionTop, panel.width, Parameters::label_height / 2);
    std::string status = card->StatusText();
    if (!status.empty())
    {
        CenteredText(status, row, Parameters::small_text_size);
        row.top += row.height;
    }

    // Add one word at a time. If it won't fit, draw the line and start a new one.
    const unsigned size = Parameters::label_text_size;
    sf::Text text("", font, size);
    text.setPosition(panel.left + Parameters::panel_padding, row.top + Parameters::panel_gap);
    const float maxWidth = panel.width - 2 * Parameters::panel_padding;
    const float lineHeight = size + Parameters::layout_unit;
    std::istringstream words(rune.description);
    std::string word;
    std::string line;
    while (words >> word)
    {
        std::string longerLine = line.empty() ? word : line + " " + word;
        text.setString(longerLine);
        if (!line.empty() && text.getLocalBounds().width > maxWidth)
        {
            text.setString(line);
            Renderer::queue(text);
            text.move(0, lineHeight);
            line = word;
        }
        else
            line = longerLine;
    }
    if (!line.empty())
    {
        text.setString(line);
        Renderer::queue(text);
    }
}

// Centre the visible letters inside the box. Shorten the font size if the label is too wide.
void Game1::CenteredText(const std::string& name, sf::FloatRect box, unsigned size,
                  sf::Color color)
{
    sf::Text text(name, font, size);
    text.setFillColor(color);
    float measuredWidth = text.getLocalBounds().width;
    float availableWidth = box.width - 2 * Parameters::layout_unit;
    if (measuredWidth > availableWidth)
        text.setCharacterSize(unsigned(size * availableWidth / measuredWidth));
    sf::FloatRect bounds = text.getLocalBounds();
    text.setPosition(box.left + (box.width - bounds.width) / 2 - bounds.left,
                     box.top + (box.height - bounds.height) / 2 - bounds.top);
    Renderer::queue(text);
}

void Game1::DrawPanel(sf::FloatRect box, sf::Color fill)
{
    Sprite panel;
    panel.bounds = box;
    panel.Draw(fill);
}

void Game1::DrawLabel(const std::string& label, sf::FloatRect box, unsigned size, sf::Color color)
{
    DrawPanel(box);
    CenteredText(label, box, size, color);
}

void Game1::DrawButton(const std::string& label, sf::FloatRect box, sf::Vector2f mouse)
{
    sf::Color fill = box.contains(mouse) ? sf::Color(48, 48, 48) : sf::Color::Black;
    DrawPanel(box, fill);
    CenteredText(label, box, Parameters::label_text_size);
}

