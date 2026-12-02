#include "Game1.hpp"
#include "engine/game_system.hpp"
#include "engine/renderer.hpp"
#include "views/scenes.hpp"
#include <algorithm>
#include <memory>

// Screen changes and shared content

// Like LoadContent in MonoGame, load the shared font and images once before the game loop.
bool Game1::LoadContent(const std::filesystem::path& gameFolder)
{
    // Try the fantasy font first and fall back to Segoe UI. Run needs a font to draw the screens.
    if (!font.loadFromFile("C:/Windows/Fonts/Gabriola.ttf") &&
        !font.loadFromFile("C:/Windows/Fonts/segoeui.ttf"))
        return false;

    // Keep the portraits on their original transparent canvas so they line up with both rune frames.
    std::filesystem::path artFolder = gameFolder / "Art";
    wallTexture.loadFromFile((artFolder / "AWall.png").string());
    teamStone[Blue].loadFromFile((artFolder / "Runeblue.png").string());
    teamStone[Red].loadFromFile((artFolder / "Runered.png").string());
    neutralStone.loadFromFile((artFolder / "Runegrey.png").string());
    for (int runeId = 0; runeId < RuneCount; ++runeId)
    {
        const char* imageFile = RuneCatalogue::runes[runeId].imageFile;
        if (imageFile[0] != '\0')
            runeArt[runeId].loadFromFile((artFolder / imageFile).string());
    }
    audio.Load(gameFolder / "Sound");
    return true;
}

void Game1::Run()
{
    preferences = PlayerSettings::Load(settingsPath);
    if (preferences.windowMode == WindowMode::Fullscreen && PlayerSettings::Resolutions(WindowMode::Fullscreen).empty())
        preferences.windowMode = WindowMode::Windowed;
    OpenMenu();
    GameSystem::start(preferences.DisplayMode(), Parameters::window_title, Parameters::frame_limit,
                      preferences.WindowStyle());
}

// Return to a clean menu. The engine activates the scene after input returns.
void Game1::OpenMenu()
{
    ClearMatch();
    audio.SetMusic(MusicTrack::Menu);
    GameSystem::set_active_scene(std::make_shared<MenuScene>(*this));
}

// Begin a new draft with empty hands and Blue as the first picker.
void Game1::OpenDraft()
{
    ClearMatch();
    draftedMatch = true;
    audio.SetMusic(MusicTrack::Menu);
    GameSystem::set_active_scene(std::make_shared<DraftScene>(*this));
}

// Both modes come here with two ready hands. Decide who plays first now.
void Game1::OpenBoard()
{
    turnPhase = TurnPhase::PickCard;
    std::uniform_int_distribution<int> coin(0, 1);
    turn = coin(random) == 0 ? Blue : Red;
    secondsSinceStep = 0.f;
    audio.SetMusic(MusicTrack::Battle);
    GameSystem::set_active_scene(std::make_shared<BoardScene>(*this));
}

// Window size and display mode
// Fit the whole board in the window without stretching it.
void Game1::Resize(sf::RenderWindow& window, unsigned width, unsigned height)
{
    if (width == 0 || height == 0)
        return;

    float aspect = float(width) / float(height);
    sf::View view;
    view.setCenter(Parameters::screen_width / 2, Parameters::screen_height / 2);

    // Expand the view horizontally for a wider window or vertically for a taller one so the whole layout fits.
    if (aspect > Parameters::screen_width / Parameters::screen_height)
        view.setSize(Parameters::screen_height * aspect, Parameters::screen_height);
    else
        view.setSize(Parameters::screen_width, Parameters::screen_width / aspect);

    window.setView(view);
}

void Game1::ChangeResolution()
{
    std::vector<sf::VideoMode> sizes = PlayerSettings::Resolutions(preferences.windowMode);
    if (sizes.empty())
        return;
    sf::Vector2u current = Renderer::get_window().getSize();
    sf::VideoMode next = sizes.front();

    // Start at the first preset after the last one or after a custom resize.
    for (std::size_t i = 0; i + 1 < sizes.size(); ++i)
    {
        if (sizes[i].width == current.x && sizes[i].height == current.y)
        {
            next = sizes[i + 1];
            break;
        }
    }
    ApplyWindowSettings(next);
}

void Game1::ToggleWindowMode()
{
    if (preferences.windowMode == WindowMode::Windowed)
        preferences.windowMode = WindowMode::Borderless;
    else if (preferences.windowMode == WindowMode::Borderless && !PlayerSettings::Resolutions(WindowMode::Fullscreen).empty())
        preferences.windowMode = WindowMode::Fullscreen;
    else
        preferences.windowMode = WindowMode::Windowed;
    ApplyWindowSettings(preferences.DisplayMode());
}

void Game1::ApplyWindowSettings(sf::VideoMode mode)
{
    preferences.width = mode.width;
    preferences.height = mode.height;
    sf::RenderWindow& window = Renderer::get_window();
    GameSystem::configure_window(window, mode, Parameters::window_title, Parameters::frame_limit,
                                 preferences.WindowStyle());
    Resize(window, window.getSize().x, window.getSize().y);
    preferences.Save(settingsPath);
}

// Draft and quick deal

// The draft already lists starting runes. Check what this player can still pick.
bool Game1::CanPickDraftRune(int id) const
{
    if (!FitsLegendaryLimit(id, turn))
        return false;
    for (const Card& card : hands[turn])
        if (card.runeId == id)
            return false;
    return true;
}

void Game1::DraftCard(int id)
{
    if (!RuneCatalogue::CanStartInHand(id) || !CanPickDraftRune(id))
        return;

    hands[turn].push_back(Card(id, turn));
    audio.Play(SoundEffect::Choose);
    if (hands[Blue].size() == Parameters::hand_size && hands[Red].size() == Parameters::hand_size)
    {
        OpenBoard();
        return;
    }

    SwitchTurn();
}

// Reset the match before dealing new hands or going back to the menu.
void Game1::ClearMatch()
{
    board.Clear();

    hands[Blue].clear();
    hands[Red].clear();
    waitingTriggers.clear();
    occupiedWarning = false;
    selectedHandIndex = -1;
    turn = Blue;
    druidExtraPlay = false;
}

// Skip the draft by dealing both hands at random, then use the usual board setup.
void Game1::StartQuickMatch()
{
    ClearMatch();
    draftedMatch = false;
    DealHand(Blue);
    DealHand(Red);
    OpenBoard();
}

// Restart from the beginning of the current mode, with a fresh draft or deal.
void Game1::RestartMatch()
{
    if (draftedMatch)
        OpenDraft();
    else
        StartQuickMatch();
}

// Deal from one shuffled list so the same rune can't show up twice in a hand.
void Game1::DealHand(Player player)
{
    std::vector<int> runeIds = RuneCatalogue::StartingRuneIds();
    std::shuffle(runeIds.begin(), runeIds.end(), random);
    for (int id : runeIds)
    {
        if (!FitsLegendaryLimit(id, player))
            continue;

        hands[player].push_back(Card(id, player));
        if (hands[player].size() == Parameters::hand_size)
            break;
    }
}

// Only Legendary runes count towards the limit.
bool Game1::FitsLegendaryLimit(int id, Player player) const
{
    return !RuneCatalogue::runes[id].legendary ||
           LegendaryCount(player) < Parameters::legendary_limit;
}

int Game1::LegendaryCount(Player player) const
{
    int legendaries = 0;
    for (const Card& card : hands[player])
        if (card.Details().legendary)
            ++legendaries;
    return legendaries;
}

std::string Game1::TeamName(Player player) const
{
    if (player == Blue)
        return "Blue";
    return "Red";
}

void Game1::SwitchTurn()
{
    if (turn == Blue)
        turn = Red;
    else
        turn = Blue;
}

// Board input and turn resolution

// Click a card in the hand to select it, then click an empty board square to play it.
void Game1::ClickBoard(sf::Vector2f mouse)
{
    // A player can select and place a card once the current effects have finished.
    if (turnPhase != TurnPhase::PickCard)
        return;

    int clickedCard = HandCardAt(turn, mouse);
    if (clickedCard >= 0)
    {
        selectedHandIndex = clickedCard;
        occupiedWarning = false;
        audio.Play(SoundEffect::Choose);
        return;
    }

    if (selectedHandIndex < 0)
        return;

    // SquareAt returns x as the column and y as the row. The board stores cards in row, column order.
    sf::Vector2i square = board.SquareAt(mouse);
    if (square.x < 0)
        return;

    if (board.At(square.y, square.x).cardNumber != 0)
    {
        occupiedWarning = true;
        occupiedWarningClock.restart();
        audio.Play(SoundEffect::Button);
        return;
    }
    PlayFromHand(square.y, square.x);
}

// Copy the rune to the board first. Once it is there, take it out of the player's hand.
void Game1::PlayFromHand(int row, int col)
{
    std::vector<Card>& hand = hands[turn];
    const Card& card = hand[selectedHandIndex];
    druidExtraPlay = card.Details().ability == Ability::Freebie;
    PlaceRuneOnBoard(card, row, col);
    hand.erase(hand.begin() + selectedHandIndex);
    selectedHandIndex = -1;
    occupiedWarning = false;
    turnPhase = TurnPhase::ResolveMove;
    secondsSinceStep = 0.f;
}

// Played and summoned runes both get a turn to attack as soon as they reach the board.
void Game1::PlaceRuneOnBoard(const Card& card, int row, int col)
{
    int cardNumber = board.Place(card, row, col);
    audio.Play(SoundEffect::Place);
    waitingTriggers.push_front({TriggerType::OnPlaced, cardNumber});
}

// Count real time between steps so fast and slow PCs show the same pause.
void Game1::UpdateBoard(float dt)
{
    if (turnPhase == TurnPhase::PickCard || turnPhase == TurnPhase::Finished)
        return;

    secondsSinceStep += dt;
    if (secondsSinceStep >= Parameters::step_delay)
        RunNextTurnStep();
}

// Compare the displayed scores. The higher score wins and equal scores produce a draw.
std::string Game1::MatchResult(int blueScore, int redScore) const
{
    if (blueScore > redScore)
        return "Blue wins!";
    if (redScore > blueScore)
        return "Red wins!";
    return "Draw!";
}

// Let every attack and summon finish before handing over the turn.
void Game1::RunNextTurnStep()
{
    if (turnPhase == TurnPhase::PickCard || turnPhase == TurnPhase::Finished)
        return;

    if (!waitingTriggers.empty())
    {
        // Keep a copy so we can take it off the list before it adds any follow-up triggers.
        Trigger trigger = waitingTriggers.front();
        waitingTriggers.pop_front();
        if (RunTrigger(trigger))
            secondsSinceStep = 0.f;
        return;
    }

    switch (turnPhase)
    {
    case TurnPhase::ResolveMove:
    {
        // Druid needs another card and somewhere to play it.
        const bool canPlayAgain = druidExtraPlay && !hands[turn].empty() && !board.Full();
        druidExtraPlay = false;
        if (canPlayAgain)
            turnPhase = TurnPhase::PickCard;
        else
            EndTurn();
        return;
    }
    case TurnPhase::EndTurn:
        StartNextTurn();
        return;
    case TurnPhase::StartTurn:
        // An evolution can open a square on a full board. Check after its attack.
        if (board.Full() || hands[turn].empty())
            FinishMatch();
        else
            turnPhase = TurnPhase::PickCard;
        return;
    case TurnPhase::PickCard:
    case TurnPhase::Finished:
        return;
    }
}

void Game1::FinishMatch()
{
    turnPhase = TurnPhase::Finished;
    audio.SetMusic(MusicTrack::None);
    // A tie has no victory sound.
    if (board.Score(Blue) != board.Score(Red))
        audio.Play(SoundEffect::Victory);
}

// Egg and other runes that evolve need to count this turn.
void Game1::EndTurn()
{
    turnPhase = TurnPhase::EndTurn;
    board.OnTurnEnded();
    secondsSinceStep = 0.f;
}

// Let ready runes evolve before the next player can put down a card.
void Game1::StartNextTurn()
{
    SwitchTurn();
    // A full board still gets its last evolution check, even if the incoming hand is empty.
    if (!board.Full() && hands[turn].empty())
    {
        FinishMatch();
        return;
    }
    turnPhase = TurnPhase::StartTurn;
    waitingTriggers.push_back({TriggerType::EvolveCards});
    secondsSinceStep = 0.f;
}

// Return true if this step needs a fresh pause before the next one runs.
bool Game1::RunTrigger(const Trigger& trigger)
{
    switch (trigger.type)
    {
    case TriggerType::OnPlaced:
        return OnCardPlaced(trigger.cardNumber);
    case TriggerType::Attack:
        return AttackWithCard(trigger.cardNumber);
    case TriggerType::ResolveBeaten:
    {
        DefeatResult result = board.ResolveBeaten();
        if (result == DefeatResult::None)
            return false;
        audio.Play(result == DefeatResult::Destroyed ? SoundEffect::Destroy : SoundEffect::Button);
        return true;
    }
    case TriggerType::SpawnCard:
        return SpawnCard(trigger.runeId, trigger.team, trigger.cardNumber);
    case TriggerType::EvolveCards:
        return EvolveCards();
    }
    return false;
}

bool Game1::OnCardPlaced(int cardNumber)
{
    Card* card = board.FindCard(cardNumber);
    if (card == nullptr)
        return false;

    Ability ability = card->Details().ability;
    bool spikesChanged = false;
    // These abilities can change the spikes used in the attack below.
    if (ability == Ability::Empower)
    {
        Card* ally = board.FindCard(board.FirstAlly(cardNumber));
        if (ally)
            ally->AdjustEachEdge(1);
        else
            card->AdjustEachEdge(1);
        spikesChanged = true;
    }
    else if (ability == Ability::StealBuffs)
        spikesChanged = board.TakeBuffs(cardNumber);
    else if (ability == Ability::Stink)
    {
        spikesChanged = board.WeakenNeighbours(cardNumber);
        if (spikesChanged)
            audio.Play(SoundEffect::Debuff);
    }

    bool attackChangedBoard = AttackWithCard(cardNumber, true);
    int runeToSpawn = card->SpawnRune();
    if (runeToSpawn >= 0)
    {
        // Wait for the attack to finish before adding the new rune to the board.
        Trigger spawn{TriggerType::SpawnCard, cardNumber};
        spawn.runeId = runeToSpawn;
        spawn.team = card->team;
        waitingTriggers.push_back(spawn);
    }
    if (ability == Ability::Inspire)
    {
        int ally = board.FirstAlly(cardNumber);
        if (ally != 0)
            waitingTriggers.push_back({TriggerType::Attack, ally});
    }
    return attackChangedBoard || spikesChanged;
}

bool Game1::AttackWithCard(int cardNumber, bool justPlaced)
{
    AttackResult result = board.Attack(cardNumber, justPlaced);
    if (result == AttackResult::RunesBeaten)
        waitingTriggers.push_front({TriggerType::ResolveBeaten});
    // A broken shield gets a pause. A tie or a missed attack can move on.
    return result != AttackResult::None;
}

bool Game1::SpawnCard(int id, Player team, int spawnedBy)
{
    std::vector<sf::Vector2i> openSquares = board.OpenSquares();
    if (openSquares.empty())
        return false;

    // Choose one of the empty squares at random.
    std::uniform_int_distribution<int> pickSquare(0, int(openSquares.size()) - 1);
    sf::Vector2i square = openSquares[pickSquare(random)];
    Card card(id, team);
    card.spawnedBy = spawnedBy;
    PlaceRuneOnBoard(card, square.y, square.x);
    return true;
}

bool Game1::EvolveCards()
{
    // Evolve them together. The rune played earliest attacks first.
    int replacedBales = 0;
    std::vector<int> evolved = board.EvolveReadyCards(replacedBales);
    if (replacedBales > 0)
        audio.Play(SoundEffect::Destroy);
    for (int cardNumber : evolved)
    {
        // A new Rat King also gets its summon. Other evolved forms only attack.
        TriggerType action = board.FindCard(cardNumber)->runeId == RatKing ?
                             TriggerType::OnPlaced : TriggerType::Attack;
        waitingTriggers.push_back({action, cardNumber});
    }
    return !evolved.empty();
}
