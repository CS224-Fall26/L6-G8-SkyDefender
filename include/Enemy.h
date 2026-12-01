// File: Enemy.h | Module: Feature #2 - Enemy Management Base Class (Proposal)
// Author: Fardeen Felfeli (Student ID: 10375 | GitHub: FardeenHU)

#ifndef ENEMY_H
#define ENEMY_H

#include "Coordinates.hpp"
#include <string>
#include <iostream>

class Enemy
{
private:
    Coordinates position;
    int health;
    int damageOnCollision;
    float speed;
    float height;
    float width;
    static int enemyCounter;

public:
    Enemy();
    Enemy(float x, float y, int health, float speed, int damageOnCollision, float width, float height);

    int getHealth() const;
    float getSpeed() const;
    float getWidth() const;
    float getHeight() const;
    int getDamageOnCollision() const;
    const Coordinates& getPosition() const;
    bool isAlive() const;

    float getLeft() const;
    float getRight() const;
    float getTop() const;
    float getBottom() const;

    Enemy(const Enemy&) = delete;
    Enemy& operator=(const Enemy&) = delete;

    void takeDamage(int amount);
    Enemy& operator-=(int amount);

    static int getEnemyCount();

    virtual void update(float deltaTime) = 0;
    virtual int getScoreValue() const = 0;

    virtual bool isOffScreen(float windowHeight) const;
    virtual bool isBoss() const;

    void setPosition(float x, float y);
    void setPosition(const Coordinates& newPosition);
    void moveBy(float dx, float dy);

    virtual ~Enemy();

    friend std::ostream& operator<<(std::ostream& out, const Enemy& enemy);
    friend std::istream& operator>>(std::istream& in, Enemy& enemy);
};

#endif
