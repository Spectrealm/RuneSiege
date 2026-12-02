#pragma once

#include <SFML/Window/Event.hpp>

// Scene lifecycle adapted from SET09121 Tile Engine 1.
// https://edinburgh-napier.github.io/set09121/tile_engine_1.html
class Scene
{
public:
    virtual ~Scene() = default;
    // Each screen can set itself up when it opens and clean up when it closes.
    virtual void load() {}
    virtual void unload() {}
    // The engine passes input and elapsed time to the current screen, then asks it to draw.
    virtual void handle_event(const sf::Event& event) = 0;
    virtual void update(float dt) {}
    virtual void render() = 0;
};
