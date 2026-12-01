// File: Projectile.cpp | Module: Feature #3 - Weapon System Implementation 
// Author: Arif Salam (Student ID: 11718 | GitHub: arif-sultan)

#include "../include/Projectile.hpp"

Projectile::Projectile()
    : damage(10), speed(640.0f), active(true), position(0.0f, 0.0f) {
    shape.setSize(sf::Vector2f(6.0f, 18.0f));
    shape.setFillColor(sf::Color(255, 225, 70));
    shape.setPosition({position.getX(), position.getY()});
}

Projectile::Projectile(int initDamage, float initSpeed, float startX, float startY)
    : damage(initDamage), speed(initSpeed), active(true), position(startX, startY) {
    shape.setSize(sf::Vector2f(6.0f, 18.0f));
    shape.setFillColor(sf::Color(255, 225, 70));
    shape.setPosition({position.getX(), position.getY()});
}

Projectile::~Projectile() {}

void Projectile::update(float deltaTime) {
    if (!active) {
        return;
    }

    float newY = position.getY() - speed * deltaTime;
    position.setY(newY);
    shape.setPosition({position.getX(), position.getY()});

    if (newY + shape.getSize().y < 0.0f) {
        active = false;
    }
}

void Projectile::render(sf::RenderWindow& window) const {
    if (active) {
        window.draw(shape);
    }
}

void Projectile::deactivate() {
    active = false;
}

int Projectile::getDamage() const {
    return damage;
}

float Projectile::getSpeed() const {
    return speed;
}

bool Projectile::isActive() const {
    return active;
}

const Coordinates& Projectile::getPosition() const {
    return position;
}

sf::FloatRect Projectile::getBounds() const {
    return shape.getGlobalBounds();
}
