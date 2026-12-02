#include "renderer.hpp"
#include <queue>
#include <utility>

namespace
{
    std::queue<std::unique_ptr<sf::Drawable>> drawables;
    sf::RenderWindow* render_window = nullptr;
}

void Renderer::initialise(sf::RenderWindow& window)
{
    render_window = &window;
}

sf::RenderWindow& Renderer::get_window()
{
    return *render_window;
}

void Renderer::shutdown()
{
    while (!drawables.empty())
        drawables.pop();
    render_window = nullptr;
}

void Renderer::queue_drawable(std::unique_ptr<sf::Drawable> drawable)
{
    drawables.push(std::move(drawable));
}

void Renderer::render()
{
    // Draw in the order we added things. That's how the pictures stay on top of the frames.
    while (!drawables.empty())
    {
        render_window->draw(*drawables.front());
        drawables.pop();
    }
}
