// File: Projectile.hpp | Module: Feature #3 - Weapon System (Proposal)
// Author: Arif Salam (Student ID: 11718 | GitHub: arif-sultan)

#ifndef PROJECTILE_HPP
#define PROJECTILE_HPP

#include <SFML/Graphics.hpp>
#include "Coordinates.hpp"
using namespace std;

class Projectile {
private:
    int damage;
    float speed;
    bool active;
    Coordinates position;
    sf::RectangleShape shape;

public:
    Projectile();
    Projectile(int initDamage, float initSpeed, float startX, float startY);
    ~Projectile();

    void update(float deltaTime);
    void render(sf::RenderWindow& window) const;
    void deactivate();

    int getDamage() const;
    float getSpeed() const;
    bool isActive() const;
    const Coordinates& getPosition() const;
    sf::FloatRect getBounds() const;
};

#endif
