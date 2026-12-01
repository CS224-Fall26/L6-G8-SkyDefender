// File: Obstacle.cpp | Module: Obstacle Entity Implementation 
// Author: Arjun (Student ID: 11799 | GitHub: Arjun-Meghwar)

#include "../include/Obstacle.hpp"

Obstacle::Obstacle(const std::string& obstacleType, float startX, float startY,
                   float moveSpeed, float w, float h, int damage)
    : type(obstacleType),
      speed(moveSpeed),
      width(w),
      height(h),
      damageOnCollision(damage),
      active(true),
      position(startX, startY)
{
}

void Obstacle::update(float deltaTime, float windowHeight)
{
    if (!active)
    {
        return;
    }

    float nextY = position.getY() + speed * deltaTime;
    position.setY(nextY);

    if (position.getY() > windowHeight + height)
    {
        active = false;
    }
}

void Obstacle::deactivate()
{
    active = false;
}

std::string Obstacle::getType() const
{
    return type;
}

float Obstacle::getSpeed() const
{
    return speed;
}

float Obstacle::getWidth() const
{
    return width;
}

float Obstacle::getHeight() const
{
    return height;
}

int Obstacle::getDamageOnCollision() const
{
    return damageOnCollision;
}

bool Obstacle::isActive() const
{
    return active;
}

const Coordinates& Obstacle::getPosition() const
{
    return position;
}

sf::FloatRect Obstacle::getBounds() const
{
    return sf::FloatRect({position.getX(), position.getY()}, {width, height});
}
