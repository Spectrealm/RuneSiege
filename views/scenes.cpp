#include "scenes.hpp"
#include "Sprite.hpp"
#include "game/Game1.hpp"
#include "engine/renderer.hpp"

namespace
{
    const float menuWidth = 56 * Parameters::layout_unit;
    const float titleHeight = 14 * Parameters::layout_unit;
    const float menuRowSpacing = Parameters::label_height + Parameters::panel_gap;
    const float menuHeight = titleHeight + 4 * menuRowSpacing;
    const float menuLeft = (Parameters::screen_width - menuWidth) / 2;
    const float menuTop = (Parameters::screen_height - menuHeight) / 2;

    sf::FloatRect VisibleArea(const sf::View& view)
    {
        sf::Vector2f size = view.getSize();
        return {view.getCenter() - size / 2.f, size};
    }
}

void RuneScene::handle_event(const sf::Event& event)
{
    sf::RenderWindow& window = Renderer::get_window();
    switch (event.type)
    {
    case sf::Event::Resized:
        game.Resize(window, event.size.width, event.size.height);
        break;
    case sf::Event::MouseButtonPressed:
        // Turn the mouse's window position into the same coordinates used by the buttons.
        if (event.mouseButton.button == sf::Mouse::Left)
            click(window.mapPixelToCoords({event.mouseButton.x, event.mouseButton.y}));
        else if (event.mouseButton.button == sf::Mouse::Right)
            right_click();
        break;
    default:
        break;
    }
}

void RuneScene::update(float dt)
{
    // The fire fills the visible game area and reacts to the mouse inside it.
    sf::RenderWindow& window = Renderer::get_window();
    sf::FloatRect area = VisibleArea(window.getView());
    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    game.fire.Update(dt, area, mouse, window.hasFocus() && area.contains(mouse));
}

void RuneScene::draw_background() const
{
    // Draw the whole wall image once across the visible area, even after a resize.
    Sprite wall;
    wall.bounds = VisibleArea(Renderer::get_window().getView());
    wall.Draw(sf::Color::Black, &game.wallTexture);
    game.fire.Draw();
}

// Main menu
void MenuScene::load()
{
    sf::RenderWindow& window = Renderer::get_window();
    game.Resize(window, window.getSize().x, window.getSize().y);
    const float firstRow = menuTop + titleHeight + Parameters::panel_gap;
    const float displayRow = firstRow + 2 * menuRowSpacing;
    const float halfWidth = (menuWidth - Parameters::panel_gap) / 2;
    menuButtons[LocalDraft] = {menuLeft, firstRow, menuWidth, Parameters::label_height};
    menuButtons[LocalQuick] = {menuLeft, firstRow + menuRowSpacing, menuWidth, Parameters::label_height};
    menuButtons[Resolution] = {menuLeft, displayRow, halfWidth, Parameters::label_height};
    menuButtons[WindowMode] = {menuLeft + halfWidth + Parameters::panel_gap, displayRow, halfWidth,
                               Parameters::label_height};
    menuButtons[Quit] = {menuLeft, displayRow + menuRowSpacing, menuWidth, Parameters::label_height};
}

void MenuScene::click(sf::Vector2f mouse)
{
    for (int button = 0; button < MenuButtonCount; ++button)
    {
        if (!menuButtons[button].contains(mouse))
            continue;

        if (button != Quit)
            game.audio.Play(SoundEffect::Button);

        switch (button)
        {
        case LocalDraft: game.OpenDraft(); break;
        case LocalQuick: game.StartQuickMatch(); break;
        case Resolution: game.ChangeResolution(); break;
        case WindowMode: game.ToggleWindowMode(); break;
        case Quit: Renderer::get_window().close(); break;
        }
        return;
    }
}

void MenuScene::render()
{
    draw_background();
    game.DrawLabel(Parameters::window_title, {menuLeft, menuTop, menuWidth, titleHeight}, 2 * Parameters::heading_text_size);
    sf::RenderWindow& window = Renderer::get_window();
    // Use the current window size, including any manual resize.
    sf::Vector2u size = window.getSize();
    std::string resolution = "Resolution  " + std::to_string(size.x) + " x " + std::to_string(size.y);
    const char* windowMode = "Mode  Windowed";
    if (game.preferences.windowMode == WindowMode::Borderless)
        windowMode = "Mode  Borderless";
    else if (game.preferences.windowMode == WindowMode::Fullscreen)
        windowMode = "Mode  Fullscreen";
    const std::string labels[] = {"Local Draft", "Local Quick", resolution, windowMode, "Quit"};
    sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    for (int i = 0; i < MenuButtonCount; ++i)
        game.DrawButton(labels[i], menuButtons[i], mouse);
}
