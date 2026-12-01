// File: Boss.h | Module: Feature #2 - Enemy Management Boss Class (Proposal)
// Author: Fardeen Felfeli (Student ID: 10375 | GitHub: FardeenHU)

#ifndef BOSS_H
#define BOSS_H

#include "Enemy.h"

class Boss : public Enemy
{
private:
    int scoreValue;
    float arenaWidth;
    float targetY;
    int direction;

public:
    Boss();
    Boss(float x, float y, float arenaWidth);

    void update(float deltaTime) override;
    int getScoreValue() const override;
    bool isOffScreen(float windowHeight) const override;
    bool isBoss() const override;
};

#endif
