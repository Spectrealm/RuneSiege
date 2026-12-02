#include "game/Game1.hpp"
#include <filesystem>

int main(int argc, char* argv[])
{
    // Look for art and sound next to the .exe.
    std::filesystem::path folder;
    if (argc > 0)
        folder = std::filesystem::path(argv[0]).parent_path();

    Game1 game;
    // Without a font the menus would be blank.
    if (!game.LoadContent(folder))
        return 1;

    game.Run();
}
