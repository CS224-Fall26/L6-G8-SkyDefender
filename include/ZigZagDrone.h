// File: ZigZagDrone.h | Module: Feature #2 - Enemy Management ZigZagDrone (Proposal)
// Author: Fardeen Felfeli (Student ID: 10375 | GitHub: FardeenHU)

#ifndef ZIGZAGDRONE_H
#define ZIGZAGDRONE_H

#include "Drone.h"

class ZigZagDrone : public Drone
{
private:
    float startX;
    float amplitude;
    float swaySpeed;
    float elapsedTime;

public:
    ZigZagDrone();
    ZigZagDrone(float x, float y, float amplitude = 90.0f);

    void update(float deltaTime) override;
};

#endif
