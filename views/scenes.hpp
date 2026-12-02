#pragma once

#include "engine/scene.hpp"
#include <SFML/Graphics/Rect.hpp>
#include <vector>

class Game1;

// All three screens share mouse input and the background.
class RuneScene : public Scene
{
public:
    explicit RuneScene(Game1& game) : game(game) {}
    void handle_event(const sf::Event& event) override;
    void update(float dt) override;

protected:
    Game1& game;
    virtual void click(sf::Vector2f mouse) = 0;
    virtual void right_click() {}
    void draw_background() const;
};

class MenuScene : public RuneScene
{
public:
    using RuneScene::RuneScene;
    void load() override;
    void render() override;

private:
    enum MenuButton { LocalDraft, LocalQuick, Resolution, WindowMode, Quit, MenuButtonCount };
    sf::FloatRect menuButtons[MenuButtonCount];
    void click(sf::Vector2f mouse) override;
};

class DraftScene : public RuneScene
{
public:
    using RuneScene::RuneScene;
    void load() override;
    void render() override;

private:
    struct Choice
    {
        int runeId;
        sf::FloatRect box;
    };

    std::vector<Choice> choices;
    int CatalogueRuneAt(sf::Vector2f point) const;
    void click(sf::Vector2f mouse) override;
    void right_click() override;
};

class BoardScene : public RuneScene
{
public:
    using RuneScene::RuneScene;
    void update(float dt) override;
    void render() override;

private:
    bool CanRestart() const;
    void click(sf::Vector2f mouse) override;
    void right_click() override;
};
