// File: Obstacle.hpp | Module: Obstacle Entity (Proposal UML & Collision Integration)
// Author: Arjun (Student ID: 11799 | GitHub: Arjun-Meghwar)

#ifndef OBSTACLE_HPP
#define OBSTACLE_HPP

#include <SFML/Graphics.hpp>
#include <string>
#include "Coordinates.hpp"

class Obstacle
{
private:
    std::string type;
    float speed;
    float width;
    float height;
    int damageOnCollision;
    bool active;
    Coordinates position;

public:
    Obstacle(const std::string& obstacleType, float startX, float startY,
             float moveSpeed = 165.0f, float w = 46.0f, float h = 46.0f, int damage = 30);

    void update(float deltaTime, float windowHeight);
    void deactivate();

    std::string getType() const;
    float getSpeed() const;
    float getWidth() const;
    float getHeight() const;
    int getDamageOnCollision() const;
    bool isActive() const;
    const Coordinates& getPosition() const;
    sf::FloatRect getBounds() const;
};

#endif
