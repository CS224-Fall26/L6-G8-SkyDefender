// File: Boss.cpp | Module: Feature #2 - Enemy Management Boss Implementation 
// Author: Fardeen Felfeli (Student ID: 10375 | GitHub: FardeenHU)

#include "../include/Boss.h"

Boss::Boss()
    : Enemy(500.0f, -110.0f, 500, 115.0f, 50, 165.0f, 110.0f),
      scoreValue(2000), arenaWidth(1000.0f), targetY(125.0f), direction(1)
{
}

Boss::Boss(float x, float y, float arenaWidth)
    : Enemy(x, y, 500, 115.0f, 50, 165.0f, 110.0f),
      scoreValue(2000), arenaWidth(arenaWidth), targetY(125.0f), direction(1)
{
}

void Boss::update(float deltaTime)
{
    if (getPosition().getY() < targetY)
    {
        moveBy(0.0f, getSpeed() * deltaTime);
        return;
    }

    moveBy(direction * getSpeed() * deltaTime, 0.0f);

    if (getLeft() < 20.0f)
    {
        setPosition(20.0f + getWidth() / 2.0f, getPosition().getY());
        direction = 1;
    }
    else if (getRight() > arenaWidth - 20.0f)
    {
        setPosition(arenaWidth - 20.0f - getWidth() / 2.0f, getPosition().getY());
        direction = -1;
    }
}

int Boss::getScoreValue() const
{
    return scoreValue;
}

bool Boss::isOffScreen(float) const
{
    return false;
}

bool Boss::isBoss() const
{
    return true;
}
