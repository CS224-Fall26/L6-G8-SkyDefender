// File: ZigZagDrone.cpp | Module: Feature #2 - Enemy Management ZigZagDrone Implementation 
// Author: Fardeen Felfeli (Student ID: 10375 | GitHub: FardeenHU)

#include "../include/ZigZagDrone.h"
#include <cmath>

ZigZagDrone::ZigZagDrone()
    : Drone(0.0f, 0.0f, 20, 145.0f, 10, 150),
      startX(0.0f), amplitude(90.0f), swaySpeed(3.0f), elapsedTime(0.0f)
{
}

ZigZagDrone::ZigZagDrone(float x, float y, float amplitude)
    : Drone(x, y, 20, 145.0f, 10, 150),
      startX(x), amplitude(amplitude), swaySpeed(3.0f), elapsedTime(0.0f)
{
}

void ZigZagDrone::update(float deltaTime)
{
    Drone::update(deltaTime);
    elapsedTime += deltaTime;
    float newX = startX + amplitude * std::sin(elapsedTime * swaySpeed);
    setPosition(newX, getPosition().getY());
}
