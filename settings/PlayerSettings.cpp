#include "PlayerSettings.hpp"
#include "game/game_parameters.hpp"
#include <SFML/Window/WindowStyle.hpp>
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <random>
#include <string>

std::filesystem::path PlayerSettings::FilePath()
{
    // Save in the Windows user's own folder, including when the game is installed in Program Files.
    wchar_t* localAppData = nullptr;
    if (_wdupenv_s(&localAppData, nullptr, L"LOCALAPPDATA") != 0 || localAppData == nullptr)
        return {};
    std::filesystem::path folder(localAppData);
    std::free(localAppData);
    if (folder.empty())
        return {};
    return folder / "RuneSiege" / "settings.txt";
}

PlayerSettings PlayerSettings::Load(const std::filesystem::path& path)
{
    std::ifstream file(path);
    PlayerSettings settings;
    std::string version;
    int savedWindowMode = 0;
    // Use the defaults if we can't read the whole file.
    if (!(file >> version >> settings.width >> settings.height >> savedWindowMode) || version != "RuneSiege-4")
        return {};

    // Either both sizes are set, or both are zero to use the default.
    bool missingDimension = (settings.width == 0 && settings.height != 0) ||
                            (settings.height == 0 && settings.width != 0);
    if (missingDimension || settings.width > 16384 || settings.height > 16384)
        return {};
    if (savedWindowMode >= 0 && savedWindowMode <= 2)
        settings.windowMode = static_cast<WindowMode>(savedWindowMode);
    return settings;
}

bool PlayerSettings::Save(const std::filesystem::path& path) const
{
    if (path.empty())
        return false;
    std::error_code error;
    std::filesystem::create_directories(path.parent_path(), error);
    if (error)
        return false;

    // Save to a temporary file first. If the write fails, the last good settings are still there.
    std::filesystem::path temporary = path;
    temporary += ".tmp-" + std::to_string(std::random_device{}());
    std::ofstream file(temporary);
    file << "RuneSiege-4\n" << width << ' ' << height << ' ' << static_cast<int>(windowMode) << '\n';
    file.close();
    if (file)
    {
        std::filesystem::rename(temporary, path, error);
        if (!error)
            return true;
    }
    std::filesystem::remove(temporary, error);
    return false;
}

std::vector<sf::VideoMode> PlayerSettings::Resolutions(WindowMode windowMode)
{
    // Remember the desktop dimensions before the game can change them in fullscreen.
    static const sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    sf::VideoMode automatic = desktop;
    automatic.width = std::min(Parameters::default_window_width, desktop.width * 9 / 10);
    automatic.height = std::min(Parameters::default_window_height, desktop.height * 9 / 10);
    bool fullscreen = windowMode == WindowMode::Fullscreen;
    std::vector<sf::VideoMode> modes;
    if (!fullscreen)
        modes.push_back(automatic);

    // Fullscreen can only use sizes the monitor reports as valid.
    const unsigned sizes[][2] = {{800, 450}, {1024, 576}, {1280, 720}, {1600, 900}, {1920, 1080}};
    for (const auto& size : sizes)
    {
        sf::VideoMode mode(size[0], size[1], desktop.bitsPerPixel);
        if (mode.width > desktop.width || mode.height > desktop.height)
            continue;
        if (fullscreen ? mode.isValid() : mode != automatic)
            modes.push_back(mode);
    }

    // Some monitors have no matching presets. Offer their first mode within the 1080p cap.
    if (fullscreen && modes.empty())
    {
        for (sf::VideoMode mode : sf::VideoMode::getFullscreenModes())
            if (mode.width <= Parameters::screen_width && mode.height <= Parameters::screen_height)
                return {mode};
    }
    return modes;
}

sf::VideoMode PlayerSettings::DisplayMode() const
{
    std::vector<sf::VideoMode> modes = Resolutions(windowMode);
    if (modes.empty())
        return Resolutions().front();

    for (sf::VideoMode mode : modes)
        if (mode.width == width && mode.height == height)
            return mode;

    // The first windowed size is the default. Fullscreen starts at the largest available size.
    return windowMode == WindowMode::Fullscreen ? modes.back() : modes.front();
}

unsigned PlayerSettings::WindowStyle() const
{
    if (windowMode == WindowMode::Fullscreen)
        return sf::Style::Fullscreen;
    if (windowMode == WindowMode::Borderless)
        return sf::Style::None;
    return sf::Style::Default;
}
