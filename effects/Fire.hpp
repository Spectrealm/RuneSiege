#pragma once

#include <SFML/Graphics.hpp>
#include <box2d/box2d.h>
#include <random>
#include <vector>

class Fire
{
public:
    Fire();
    ~Fire();
    // One Fire object owns the physics world and is responsible for deleting it.
    Fire(const Fire&) = delete;
    Fire& operator=(const Fire&) = delete;

    void Update(float dt, sf::FloatRect view, sf::Vector2f mouse, bool mouseInside);
    void Draw() const;

private:
    struct Ember
    {
        b2BodyId body;
        float size;
        float startY;
        float timeLeft;
    };

    b2WorldId world;
    b2BodyId cursor;
    std::vector<Ember> embers;
    std::mt19937 random{std::random_device{}()};
    float timeToSimulate = 0;

    void Spawn(sf::FloatRect view);
    void MoveCursor(sf::Vector2f mouse, bool inside, float seconds);
    static sf::Color Colour(float rise, float time);
};
