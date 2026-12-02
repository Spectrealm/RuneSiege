#pragma once

#include <SFML/Window/VideoMode.hpp>
#include <filesystem>
#include <vector>

enum class WindowMode { Windowed, Borderless, Fullscreen };

// Keep the player's preferences together. A zero resolution chooses the default for this display.
struct PlayerSettings
{
    unsigned width = 0;
    unsigned height = 0;
    WindowMode windowMode = WindowMode::Windowed;

    static std::filesystem::path FilePath();
    static PlayerSettings Load(const std::filesystem::path& path);
    bool Save(const std::filesystem::path& path) const;
    static std::vector<sf::VideoMode> Resolutions(WindowMode mode = WindowMode::Windowed);
    sf::VideoMode DisplayMode() const;
    unsigned WindowStyle() const;
};
