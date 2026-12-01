// File: EnemyFactory.h | Module: Feature #2 - Enemy Management Factory (Proposal)
// Author: Fardeen Felfeli (Student ID: 10375 | GitHub: FardeenHU)

#ifndef ENEMYFACTORY_H
#define ENEMYFACTORY_H

#include "Enemy.h"

class EnemyFactory {
private:
    float arenaWidth;

public:
    EnemyFactory();
    explicit EnemyFactory(float arenaWidth);

    Enemy* createDrone(float x, float y) const;
    Enemy* createDrone(const Coordinates& position) const;

    Enemy* createZigZagDrone(float x, float y) const;
    Enemy* createZigZagDrone(const Coordinates& position) const;

    Enemy* createBoss(float x, float y) const;
};

#endif
