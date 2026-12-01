// File: Drone.cpp | Module: Feature #2 - Enemy Management Derived Drone Implementation 
// Author: Fardeen Felfeli (Student ID: 10375 | GitHub: FardeenHU)

#include "../include/Drone.h"

const float DRONE_SIZE = 44.0f;

Drone::Drone()
    : Enemy(0.0f, 0.0f, 30, 125.0f, 10, DRONE_SIZE, DRONE_SIZE), scoreValue(100)
{
}

Drone::Drone(float x, float y)
    : Enemy(x, y, 30, 125.0f, 10, DRONE_SIZE, DRONE_SIZE), scoreValue(100)
{
}

Drone::Drone(float x, float y, int health, float speed, int damageOnCollision, int scoreValue)
    : Enemy(x, y, health, speed, damageOnCollision, DRONE_SIZE, DRONE_SIZE), scoreValue(scoreValue)
{
}

void Drone::update(float deltaTime)
{
    moveBy(0.0f, getSpeed() * deltaTime);
}

int Drone::getScoreValue() const
{
    return scoreValue;
}
