// File: PowerUp.hpp | Module: Feature #5 - Power-ups (Proposal)
// Author: Arif Salam (Student ID: 11718 | GitHub: arif-sultan)

#ifndef POWERUP_HPP
#define POWERUP_HPP

#include <SFML/Graphics.hpp>
#include "Coordinates.hpp"
#include "Aircraft.hpp"
#include "Weapon.hpp"

enum class PowerUpType
{
    Health,
    Shield,
    RapidFire
};

class PowerUp
{
private:
    PowerUpType type;
    Coordinates position;
    float fallSpeed;
    bool active;
    sf::RectangleShape shape;

public:
    PowerUp(PowerUpType powerType, float startX, float startY, float speed = 135.0f);

    void update(float deltaTime, float windowHeight);
    void render(sf::RenderWindow& window) const;

    void applyEffect(Aircraft& player, Weapon& weapon, float& rapidFireTimer);
    void deactivate();

    bool isActive() const;
    PowerUpType getType() const;
    sf::FloatRect getBounds() const;
};

#endif
