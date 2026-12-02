#include "Sprite.hpp"
#include "engine/renderer.hpp"
#include <algorithm>

void Sprite::Draw(sf::Color fill, const sf::Texture* texture) const
{
    sf::RectangleShape shape({bounds.width, bounds.height});
    shape.setPosition(bounds.left, bounds.top);
    if (texture && texture->getSize().x > 0)
        shape.setTexture(texture);
    else
        shape.setFillColor(fill);
    Renderer::queue(shape);
}

void Sprite::DrawImage(const sf::Texture& image, sf::FloatRect box) const
{
    sf::Vector2u size = image.getSize();
    if (size.x == 0 || size.y == 0)
        return;

    // Use the smaller of the width and height scales so the whole image fits and keeps its proportions.
    // Centre it by adding half the leftover space to the top and left.
    float scale = std::min(box.width / size.x, box.height / size.y);
    sf::Sprite picture(image);
    picture.setScale(scale, scale);
    picture.setPosition(box.left + (box.width - size.x * scale) / 2,
                        box.top + (box.height - size.y * scale) / 2);
    Renderer::queue(picture);
}
