// File: Aircraft.hpp | Module: Feature #1 - Aircraft Control (Proposal)
// Author: Arif Salam (Student ID: 11718 | GitHub: arif-sultan)

#ifndef AIRCRAFT_HPP
#define AIRCRAFT_HPP

#include <SFML/Graphics.hpp>
#include <string>
#include "Coordinates.hpp"
using namespace std;

class Aircraft {
private:
    int health;
    int maxHealth;
    float speed;
    int lives;
    int bombs;
    bool shieldActive;
    float spawnX;
    float spawnY;
    Coordinates position;
    sf::RectangleShape body;

public:
    Aircraft();
    Aircraft(int initHealth, float initSpeed, int initLives, int initBombs, float startX, float startY);
    ~Aircraft();

    void move(float dirX, float dirY, float deltaTime, float windowWidth, float windowHeight);
    void handleInput(float deltaTime, float windowWidth, float windowHeight);

    void takeDamage(int amount);
    void takeDamage(int amount, bool bypassShield);

    void heal(int amount);
    bool useBomb();
    void respawn(float startX, float startY);
    void setShield(bool active);

    void render(sf::RenderWindow& window) const;

    int getHealth() const;
    int getMaxHealth() const;
    float getSpeed() const;
    int getLives() const;
    int getBombs() const;
    bool isShieldActive() const;
    bool isAlive() const;
    const Coordinates& getPosition() const;
    sf::FloatRect getBounds() const;

    void setSpeed(float newSpeed);
};

#endif
