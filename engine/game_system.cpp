#include "game_system.hpp"
#include "renderer.hpp"
#include "scene.hpp"
#include <utility>

std::shared_ptr<Scene> GameSystem::_active_scene;
std::shared_ptr<Scene> GameSystem::_next_scene;

void GameSystem::start(sf::VideoMode mode, const std::string& title,
                       unsigned frame_limit, unsigned style)
{
    sf::RenderWindow window;
    configure_window(window, mode, title, frame_limit, style);
    Renderer::initialise(window);

    // Restart the clock each frame so the scene gets the seconds since the last frame.
    sf::Clock clock;
    while (window.isOpen())
        run_frame(window, clock.restart().asSeconds());

    clean();
}

void GameSystem::configure_window(sf::RenderWindow& window, sf::VideoMode mode,
                                  const std::string& title, unsigned frame_limit, unsigned style)
{
    // Keep this same window object when changing modes so the renderer can keep using it.
    window.create(mode, title, style);
    window.setFramerateLimit(frame_limit);
}

void GameSystem::set_active_scene(std::shared_ptr<Scene> scene)
{
    // Switch after the current scene returns from its input or update function.
    _next_scene = std::move(scene);
}

void GameSystem::activate_next_scene()
{
    if (!_next_scene)
        return;

    if (_active_scene)
        _active_scene->unload();
    _active_scene = std::move(_next_scene);
    _active_scene->load();
}

void GameSystem::run_frame(sf::RenderWindow& window, float dt)
{
    activate_next_scene();

    sf::Event event{};
    while (window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            window.close();
            return;
        }
        _active_scene->handle_event(event);
        if (!window.isOpen())
            return;
        activate_next_scene();
    }

    // Update the game first so the scene draws the latest changes.
    _active_scene->update(dt);
    activate_next_scene();

    window.clear(sf::Color::Black);
    _active_scene->render();
    Renderer::render();
    window.display();
}

void GameSystem::clean()
{
    Renderer::shutdown();
    if (_active_scene)
        _active_scene->unload();
    _active_scene.reset();
    _next_scene.reset();
}
