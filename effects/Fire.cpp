#include "Fire.hpp"
#include "engine/renderer.hpp"
#include <algorithm>

namespace
{
    constexpr float pixelsPerMetre = 48.f;
    constexpr float physicsStep = 1.f / 60;
    constexpr float maxFrameTime = 0.1f;
    constexpr int solverSubsteps = 4;
    constexpr int emberLimit = 120;
    constexpr uint64_t emberLayer = 1;
    constexpr uint64_t mouseLayer = 2;
}

// Uses the world, body and collider setup from the SET09121 Physics practical.
// https://edinburgh-napier.github.io/set09121/physics.html
Fire::Fire()
{
    b2WorldDef settings = b2DefaultWorldDef();
    settings.gravity = {0, 1.15f}; // Box2D uses upwards as positive y.
    world = b2CreateWorld(&settings);

    // An invisible circle follows the mouse and pushes the embers out of its way.
    b2BodyDef mouse = b2DefaultBodyDef();
    mouse.type = b2_kinematicBody;
    mouse.isEnabled = false;
    cursor = b2CreateBody(world, &mouse);
    b2Circle circle{{0, 0}, 32.f / pixelsPerMetre};
    b2ShapeDef shape = b2DefaultShapeDef();
    shape.filter.categoryBits = mouseLayer;
    shape.filter.maskBits = emberLayer;
    b2CreateCircleShape(cursor, &shape, &circle);
}

Fire::~Fire()
{
    b2DestroyWorld(world);
}

void Fire::Update(float dt, sf::FloatRect view, sf::Vector2f mouse, bool mouseInside)
{
    // Run physics in fixed steps. Cap the catch-up time when a frame is slow.
    timeToSimulate += std::min(dt, maxFrameTime);
    int steps = static_cast<int>(timeToSimulate / physicsStep);
    if (steps == 0)
        return;

    float secondsSimulated = steps * physicsStep;
    MoveCursor(mouse, mouseInside, secondsSimulated);
    for (int i = 0; i < steps; ++i)
    {
        if (embers.size() < emberLimit)
            Spawn(view);
        b2World_Step(world, physicsStep, solverSubsteps);
    }
    timeToSimulate -= secondsSimulated;

    // Count backwards so we can remove embers without missing one.
    for (int i = static_cast<int>(embers.size()) - 1; i >= 0; --i)
    {
        embers[i].timeLeft -= secondsSimulated;
        if (embers[i].timeLeft <= 0)
        {
            b2DestroyBody(embers[i].body);
            // Move the last ember into this slot before dropping the old slot.
            embers[i] = embers.back();
            embers.pop_back();
        }
    }
}

void Fire::Draw() const
{
    sf::RectangleShape square;
    for (const Ember& ember : embers)
    {
        b2Vec2 position = b2Body_GetPosition(ember.body);
        square.setSize({ember.size, ember.size});
        square.setOrigin(ember.size / 2, ember.size / 2);
        // Box2D measures up in metres. SFML measures down in pixels.
        square.setPosition(position.x * pixelsPerMetre, -position.y * pixelsPerMetre);
        square.setFillColor(Colour(position.y - ember.startY, ember.timeLeft));
        Renderer::queue(square);
    }
}

void Fire::Spawn(sf::FloatRect view)
{
    std::uniform_real_distribution<float> x(view.left, view.left + view.width);
    std::uniform_real_distribution<float> drift(-0.65f, 0.65f);
    std::uniform_real_distribution<float> speed(1.25f, 2.5f);
    std::uniform_real_distribution<float> size(4.f, 8.f);
    std::uniform_real_distribution<float> life(1.35f, 2.15f);
    float width = size(random);
    // Start just below the screen so the ember rises into view.
    float startY = -(view.top + view.height + width) / pixelsPerMetre;

    b2BodyDef settings = b2DefaultBodyDef();
    settings.type = b2_dynamicBody;
    settings.position = {x(random) / pixelsPerMetre, startY};
    settings.linearVelocity = {drift(random), speed(random)};
    settings.linearDamping = 0.3f;
    settings.fixedRotation = true;
    b2BodyId body = b2CreateBody(world, &settings);

    b2ShapeDef shape = b2DefaultShapeDef();
    shape.material.restitution = 0.2f;
    shape.filter.categoryBits = emberLayer;
    shape.filter.maskBits = mouseLayer;
    b2Polygon square = b2MakeBox(width / (2 * pixelsPerMetre), width / (2 * pixelsPerMetre));
    b2CreatePolygonShape(body, &shape, &square);
    embers.push_back({body, width, startY, life(random)});
}

void Fire::MoveCursor(sf::Vector2f mouse, bool inside, float seconds)
{
    bool active = b2Body_IsEnabled(cursor);
    if (!inside)
    {
        if (active)
            b2Body_Disable(cursor);
        return;
    }

    b2Vec2 target{mouse.x / pixelsPerMetre, -mouse.y / pixelsPerMetre};
    b2Vec2 position = b2Body_GetPosition(cursor);
    b2Vec2 movement{target.x - position.x, target.y - position.y};
    if (!active || b2LengthSquared(movement) > 25)
    {
        b2Body_SetTransform(cursor, target, b2Rot_identity);
        b2Body_SetLinearVelocity(cursor, {0, 0});
        if (!active)
            b2Body_Enable(cursor);
        return;
    }

    // Move the circle towards the mouse so it can push embers on the way.
    b2Body_SetLinearVelocity(cursor, {movement.x / seconds, movement.y / seconds});
}

sf::Color Fire::Colour(float rise, float time)
{
    float height = std::clamp(rise / 4.f, 0.f, 1.f);
    auto green = static_cast<sf::Uint8>(45 + height * 175);
    auto alpha = static_cast<sf::Uint8>(218 * std::min(1.f, time / 0.45f));
    return {255, green, 24, alpha};
}
