#pragma once

#include <SFML/Graphics.hpp>

// Cards and menu buttons share these drawing methods and a rectangle for hit testing.
class Sprite
{
public:
    // This box tells us where to draw the sprite and whether the mouse is inside it.
    sf::FloatRect bounds;

    // Fill the rectangle with a texture when one is available, or use the given colour.
    void Draw(sf::Color fill, const sf::Texture* texture = nullptr) const;

    // Draw a texture inside a rectangle. An empty texture has no pixels to draw or size to scale.
    void DrawImage(const sf::Texture& image, sf::FloatRect box) const;
};
