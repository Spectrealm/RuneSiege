#pragma once

#include "Board.hpp"
#include "effects/GameAudio.hpp"
#include "game_parameters.hpp"
#include "settings/PlayerSettings.hpp"
#include "effects/Fire.hpp"
#include <deque>
#include <filesystem>
#include <random>
#include <string>
#include <vector>

// While a rune attacks or evolves, the player waits. PickCard is when they can play again.
enum class TurnPhase { PickCard, ResolveMove, EndTurn, StartTurn, Finished };
// A trigger tells the game what to do next, such as attack or spawn a rune.
enum class TriggerType { OnPlaced, Attack, ResolveBeaten, SpawnCard, EvolveCards };

// Use the card number to find a placed rune again. It may have moved since this trigger was added.
// For a spawn, runeId and team tell us what to create and who owns it.
struct Trigger
{
    TriggerType type;
    int cardNumber = 0;
    int runeId = 0;
    Player team = Blue;
};

// Holds one match and shared artwork while the engine switches scenes.
class Game1
{
public:
    bool LoadContent(const std::filesystem::path& gameFolder);
    void Run();

private:
    friend class RuneScene;
    friend class MenuScene;
    friend class DraftScene;
    friend class BoardScene;

    // Shared assets stay loaded as the active scene changes.
    sf::Font font;
    sf::Texture wallTexture;
    sf::Texture runeArt[RuneCount];
    // Blue and Red index the team textures. Only empty board squares use neutral stone.
    sf::Texture teamStone[2];
    sf::Texture neutralStone;
    GameAudio audio;
    Fire fire;
    PlayerSettings preferences;
    std::filesystem::path settingsPath = PlayerSettings::FilePath();
    std::mt19937 random{std::random_device{}()};

    // The board sits above the middle so there is room for the hand underneath.
    Board board{Parameters::screen_width / 2, Parameters::content_top + Parameters::board_panel_size / 2};
    bool draftedMatch = false;
    // Each team has its own hand. Picking adds a card and playing takes it out.
    std::vector<Card> hands[2];
    Player turn = Blue;
    int selectedHandIndex = -1; // Which slot the player clicked. -1 means they have not picked one.

    // Take the next trigger from the front. Follow-up effects can go at the front or back.
    std::deque<Trigger> waitingTriggers;
    TurnPhase turnPhase = TurnPhase::PickCard;
    float secondsSinceStep = 0.f; // Leave a pause so the player can see each change happen.
    bool druidExtraPlay = false;

    // The board screen shows a short warning for an occupied square.
    bool occupiedWarning = false;
    sf::Clock occupiedWarningClock;

    // Screen changes and shared content
    void OpenMenu();
    void OpenDraft();
    void OpenBoard();
    void Resize(sf::RenderWindow& window, unsigned width, unsigned height);
    void ChangeResolution();
    void ToggleWindowMode();
    void ApplyWindowSettings(sf::VideoMode mode);

    // Draft and quick deal
    bool CanPickDraftRune(int id) const;
    void DraftCard(int id);
    void ClearMatch();
    void StartQuickMatch();
    void RestartMatch();
    void DealHand(Player player);
    bool FitsLegendaryLimit(int id, Player player) const;
    int LegendaryCount(Player player) const;
    std::string TeamName(Player player) const;
    void SwitchTurn();

    // Board input and turn resolution
    void ClickBoard(sf::Vector2f mouse);
    void PlayFromHand(int row, int col);
    void PlaceRuneOnBoard(const Card& card, int row, int col);
    void UpdateBoard(float dt);
    std::string MatchResult(int blueScore, int redScore) const;
    void RunNextTurnStep();
    void FinishMatch();
    void EndTurn();
    void StartNextTurn();
    bool RunTrigger(const Trigger& trigger);
    bool OnCardPlaced(int cardNumber);
    bool AttackWithCard(int cardNumber, bool justPlaced = false);
    bool SpawnCard(int id, Player team, int spawnedBy);
    bool EvolveCards();

    // Drawing shared across scenes
    sf::FloatRect HandBox(Player team, int index, float top = Parameters::hand_top) const;
    int HandCardAt(Player team, sf::Vector2f mouse, float top = Parameters::hand_top) const;
    void AddHandToDrawList(Player team, std::vector<const Card*>& drawList, float top = Parameters::hand_top);
    void DrawCards(const std::vector<const Card*>& drawList, const Card* selectedCard);
    void DrawRuneInfo(const Card* card, sf::FloatRect panel, sf::FloatRect heading = {});
    void CenteredText(const std::string& name, sf::FloatRect box, unsigned size,
                      sf::Color color = sf::Color::White);
    void DrawPanel(sf::FloatRect box, sf::Color fill = sf::Color::Black);
    void DrawLabel(const std::string& label, sf::FloatRect box, unsigned size = Parameters::label_text_size,
                   sf::Color color = sf::Color::White);
    void DrawButton(const std::string& label, sf::FloatRect box, sf::Vector2f mouse);
};
