// File: Weapon.hpp | Module: Feature #3 - Weapon System (Proposal)
// Author: Arif Salam (Student ID: 11718 | GitHub: arif-sultan)

#ifndef WEAPON_HPP
#define WEAPON_HPP

#include <string>
#include <vector>
#include "Projectile.hpp"
using namespace std;

class Weapon {
private:
    string name;
    int damage;
    float fireRate;
    int ammo;
    int cost;
    float cooldownTimer;

public:
    Weapon();
    Weapon(const string& weaponName, int initDamage, float initFireRate, int initAmmo, int initCost);
    ~Weapon();

    void update(float deltaTime);
    bool canFire() const;
    void fire(float startX, float startY, vector<Projectile>& projectiles);

    void reload(int amount);

    string getName() const;
    int getDamage() const;
    float getFireRate() const;
    int getAmmo() const;
    int getCost() const;
    void setFireRate(float newFireRate);
};

#endif
