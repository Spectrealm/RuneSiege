#pragma once

#include <memory>
#include <string>

class Scene;

namespace sf
{
    class RenderWindow;
    class VideoMode;
}

// GameSystem and scene switching adapted from SET09121 Tile Engine 1.
// https://edinburgh-napier.github.io/set09121/tile_engine_1.html
class GameSystem
{
public:
    static void start(sf::VideoMode mode, const std::string& title,
                      unsigned frame_limit, unsigned style);
    static void configure_window(sf::RenderWindow& window, sf::VideoMode mode,
                                 const std::string& title, unsigned frame_limit, unsigned style);
    static void set_active_scene(std::shared_ptr<Scene> scene);

private:
    static std::shared_ptr<Scene> _active_scene;
    static std::shared_ptr<Scene> _next_scene;

    static void activate_next_scene();
    static void run_frame(sf::RenderWindow& window, float dt);
    static void clean();
};
