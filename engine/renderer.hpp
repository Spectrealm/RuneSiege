#pragma once

#include <SFML/Graphics.hpp>
#include <memory>

// Renderer adapted from SET09121 PacMan 1.
// https://edinburgh-napier.github.io/set09121/pacman1.html
namespace Renderer
{
    void initialise(sf::RenderWindow& window);
    sf::RenderWindow& get_window();
    void shutdown();
    void render();
    void queue_drawable(std::unique_ptr<sf::Drawable> drawable);

    // Keep a copy because the original shape might be gone by the time the window draws it.
    template <typename Drawable>
    void queue(const Drawable& drawable)
    {
        queue_drawable(std::make_unique<Drawable>(drawable));
    }
}
