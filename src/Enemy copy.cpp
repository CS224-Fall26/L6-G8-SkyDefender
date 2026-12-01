// File: Enemy.cpp | Module: Feature #2 - Enemy Management Base Implementation
// Author: Fardeen Felfeli (Student ID: 10375 | GitHub: FardeenHU)

#include "../include/Enemy.h"

int Enemy::enemyCounter = 0;

Enemy::Enemy() : position(), health(1), damageOnCollision(0), speed(0.0f), height(0.0f), width(0.0f)
{
    ++enemyCounter;
}

Enemy::Enemy(float x, float y, int health, float speed, int damageOnCollision, float width, float height)
    : position(x, y), health(health), damageOnCollision(damageOnCollision),
      speed(speed), height(height), width(width)
{
    ++enemyCounter;
}

int Enemy::getHealth() const
{
    return health;
}

float Enemy::getSpeed() const
{
    return speed;
}

float Enemy::getWidth() const
{
    return width;
}

float Enemy::getHeight() const
{
    return height;
}

int Enemy::getDamageOnCollision() const
{
    return damageOnCollision;
}

const Coordinates& Enemy::getPosition() const
{
    return position;
}

bool Enemy::isAlive() const
{
    return health > 0;
}

void Enemy::takeDamage(int amount)
{
    if (amount <= 0)
    {
        return;
    }

    health -= amount;
    if (health < 0)
    {
        health = 0;
    }
}

Enemy& Enemy::operator-=(int amount)
{
    takeDamage(amount);
    return (*this);
}

int Enemy::getEnemyCount()
{
    return enemyCounter;
}

std::ostream& operator<<(std::ostream& out, const Enemy& enemy)
{
    out << "Enemy [hp " << enemy.getHealth()
        << ", pos (" << enemy.getPosition().getX() << ", "
        << enemy.getPosition().getY() << ")]";
    return out;
}

std::istream& operator>>(std::istream& in, Enemy& enemy)
{
    float x = 0.0f;
    float y = 0.0f;

    std::cout << "Enter health: ";
    in >> enemy.health;
    std::cout << "Enter speed: ";
    in >> enemy.speed;
    std::cout << "Enter width: ";
    in >> enemy.width;
    std::cout << "Enter height: ";
    in >> enemy.height;
    std::cout << "Enter damage on collision: ";
    in >> enemy.damageOnCollision;
    std::cout << "Enter x position: ";
    in >> x;
    std::cout << "Enter y position: ";
    in >> y;

    if (in)
    {
        enemy.position.setPosition(x, y);
    }
    return in;
}

void Enemy::setPosition(float x, float y)
{
    position.setPosition(x, y);
}

void Enemy::setPosition(const Coordinates& newPosition)
{
    position = newPosition;
}

void Enemy::moveBy(float dx, float dy)
{
    position = position + Coordinates(dx, dy);
}

float Enemy::getLeft() const
{
    return position.getX() - width / 2.0f;
}

float Enemy::getRight() const
{
    return position.getX() + width / 2.0f;
}

float Enemy::getTop() const
{
    return position.getY() - height / 2.0f;
}

float Enemy::getBottom() const
{
    return position.getY() + height / 2.0f;
}

bool Enemy::isOffScreen(float windowHeight) const
{
    return getTop() > windowHeight;
}

bool Enemy::isBoss() const
{
    return false;
}

Enemy::~Enemy()
{
    --enemyCounter;
}
