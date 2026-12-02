#include "scenes.hpp"
#include "game/Game1.hpp"
#include "engine/renderer.hpp"

namespace
{
    const float boardLeft = (Parameters::screen_width - Parameters::board_panel_size) / 2;
    const sf::FloatRect boardPanel(boardLeft, Parameters::content_top,
                                  Parameters::board_panel_size, Parameters::board_panel_size);
    const sf::FloatRect infoArea(Parameters::screen_margin, Parameters::content_top,
                                 Parameters::info_width, Parameters::info_height);
    const sf::FloatRect runeHeading(infoArea.left, Parameters::screen_margin, infoArea.width, Parameters::label_height);
    const sf::FloatRect opponentPanel(Parameters::screen_width - Parameters::screen_margin - infoArea.width,
                                      infoArea.top, infoArea.width, infoArea.height);
    const sf::FloatRect opponentHeading(opponentPanel.left, opponentPanel.top,
                                        opponentPanel.width, Parameters::label_height);
    const float buttonWidth = (opponentPanel.width - Parameters::panel_gap) / 2;
    const sf::FloatRect restartButton(opponentPanel.left, Parameters::screen_margin,
                                    buttonWidth, Parameters::label_height);
    const sf::FloatRect quitButton(restartButton.left + buttonWidth + Parameters::panel_gap, restartButton.top,
                                 buttonWidth, restartButton.height);

    // Keep space for all nine runes and their spikes, even as the opponent plays cards.
    sf::FloatRect OpponentCardBox(int index)
    {
        const int columns = Parameters::board_size;
        const float gap = Parameters::card_gap;
        const float gridSize = opponentPanel.width - 2 * Parameters::panel_padding;
        const float cardSize = (gridSize - (columns - 1) * gap) / columns;
        const float step = cardSize + gap;
        const float top = opponentHeading.top + opponentHeading.height +
                          (opponentPanel.height - opponentHeading.height - gridSize) / 2;
        return {opponentPanel.left + Parameters::panel_padding + (index % columns) * step,
                top + (index / columns) * step, cardSize, cardSize};
    }
}

bool BoardScene::CanRestart() const
{
    // Restart is for an in-progress match. Results leave the Quit button available.
    return game.turnPhase != TurnPhase::Finished;
}

void BoardScene::click(sf::Vector2f mouse)
{
    if (quitButton.contains(mouse))
        game.OpenMenu();
    else if (CanRestart() && restartButton.contains(mouse))
        game.RestartMatch();
    else
        game.ClickBoard(mouse);
}

void BoardScene::right_click()
{
    if (game.turnPhase == TurnPhase::Finished)
        game.OpenMenu();
    else if (game.turnPhase == TurnPhase::PickCard)
    {
        game.selectedHandIndex = -1;
        game.occupiedWarning = false;
    }
}

void BoardScene::update(float dt)
{
    RuneScene::update(dt);
    game.UpdateBoard(dt);
}

void BoardScene::render()
{
    draw_background();
    game.DrawPanel(boardPanel);
    sf::RenderWindow& window = Renderer::get_window();
    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    game.DrawButton("Quit", quitButton, mouse);
    if (CanRestart())
        game.DrawButton("Restart", restartButton, mouse);

    // Make a fresh list each frame because a rune can move from a hand to the board.
    std::vector<const Card*> drawList;
    game.board.Draw(drawList, game.neutralStone);
    const Card* selectedCard = nullptr;
    if (game.turnPhase != TurnPhase::Finished)
    {
        const float handLabelLeft = (Parameters::screen_width - Parameters::info_width) / 2;
        game.DrawLabel(game.TeamName(game.turn) + "'s hand",
                       {handLabelLeft, Parameters::hand_label_top, Parameters::info_width, Parameters::label_height});
        game.AddHandToDrawList(game.turn, drawList);
        if (game.selectedHandIndex >= 0)
            selectedCard = &game.hands[game.turn][game.selectedHandIndex];

        Player opponent = game.turn == Blue ? Red : Blue;
        game.DrawPanel(opponentPanel);
        game.CenteredText(game.TeamName(opponent) + "'s remaining runes", opponentHeading, Parameters::label_text_size);
        std::vector<Card>& opponentHand = game.hands[opponent];
        for (int index = 0; index < int(opponentHand.size()); ++index)
        {
            Card& card = opponentHand[index];
            card.bounds = OpponentCardBox(index);
            drawList.push_back(&card);
        }
    }

    game.DrawCards(drawList, selectedCard);

    const Card* inspectedCard = selectedCard;
    for (const Card* card : drawList)
    {
        if (card->bounds.contains(mouse))
        {
            inspectedCard = card;
            break;
        }
    }

    int blueScore = game.board.Score(Blue);
    int redScore = game.board.Score(Red);
    game.DrawLabel("Blue " + std::to_string(blueScore) + "    Red " + std::to_string(redScore),
                   {boardLeft, Parameters::screen_margin, boardPanel.width, Parameters::label_height});
    game.DrawRuneInfo(inspectedCard, infoArea, runeHeading);
    if (game.occupiedWarning && game.occupiedWarningClock.getElapsedTime().asSeconds() < Parameters::move_error_seconds)
        game.DrawLabel("That square is occupied.",
                       {boardLeft, Parameters::content_top + boardPanel.height + Parameters::panel_gap,
                        boardPanel.width, Parameters::label_height - Parameters::panel_gap},
                       Parameters::small_text_size, sf::Color(255, 190, 153));
    if (game.turnPhase == TurnPhase::Finished)
        game.DrawLabel(game.MatchResult(blueScore, redScore),
                       {boardLeft, Parameters::hand_top, boardPanel.width, Parameters::label_height},
                       Parameters::heading_text_size);
}
