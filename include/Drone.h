// File: Drone.h | Module: Feature #2 - Enemy Management Derived Drone (Proposal)
// Author: Fardeen Felfeli (Student ID: 10375 | GitHub: FardeenHU)

#ifndef DRONE_H
#define DRONE_H

#include "Enemy.h"

class Drone : public Enemy
{
private:
    int scoreValue;

protected:
    Drone(float x, float y, int health, float speed, int damageOnCollision, int scoreValue);

public:
    Drone();
    Drone(float x, float y);

    void update(float deltaTime) override;
    int getScoreValue() const override;
};

#endif
