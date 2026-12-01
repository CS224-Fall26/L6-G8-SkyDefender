// File: PowerUp.cpp | Module: Feature #5 - Power-ups Implementation 
// Author: Arif Salam (Student ID: 11718 | GitHub: arif-sultan)

#include "../include/PowerUp.hpp"

PowerUp::PowerUp(PowerUpType powerType, float startX, float startY, float speed)
    : type(powerType), position(startX, startY), fallSpeed(speed), active(true)
{
    shape.setSize(sf::Vector2f(28.0f, 28.0f));
    shape.setPosition({position.getX(), position.getY()});
    shape.setOutlineThickness(2.0f);
    shape.setOutlineColor(sf::Color::White);

    if (type == PowerUpType::Health)
    {
        shape.setFillColor(sf::Color(65, 225, 125));
    }
    else if (type == PowerUpType::Shield)
    {
        shape.setFillColor(sf::Color(0, 220, 240));
    }
    else
    {
        shape.setFillColor(sf::Color(255, 215, 70));
    }
}

void PowerUp::update(float deltaTime, float windowHeight)
{
    if (!active)
    {
        return;
    }

    float nextY = position.getY() + fallSpeed * deltaTime;
    position.setPosition(position.getX(), nextY);
    shape.setPosition({position.getX(), position.getY()});

    if (position.getY() > windowHeight)
    {
        active = false;
    }
}

void PowerUp::render(sf::RenderWindow& window) const
{
    if (active)
    {
        window.draw(shape);
    }
}

void PowerUp::applyEffect(Aircraft& player, Weapon& weapon, float& rapidFireTimer)
{
    (void)weapon;

    if (!active)
    {
        return;
    }

    if (type == PowerUpType::Health)
    {
        player.heal(25);
    }
    else if (type == PowerUpType::Shield)
    {
        player.setShield(true);
    }
    else if (type == PowerUpType::RapidFire)
    {
        rapidFireTimer = 6.0f;
    }

    active = false;
}

void PowerUp::deactivate()
{
    active = false;
}

bool PowerUp::isActive() const
{
    return active;
}

PowerUpType PowerUp::getType() const
{
    return type;
}

sf::FloatRect PowerUp::getBounds() const
{
    return shape.getGlobalBounds();
}
