// File: Hangar.cpp | Module: Feature #7 - Weapons Hangar Implementation 
// Author: Arjun (Student ID: 11799 | GitHub: Arjun-Meghwar)

#include "../include/Hangar.hpp"

Hangar::Hangar()
    : selectedIndex(0), equippedIndex(0)
{
    weapons.push_back(Weapon("Plasma Gatling", 12, 0.20f, -1, 0));
    weapons.push_back(Weapon("Proton Cannon", 32, 0.60f, -1, 500));
    weapons.push_back(Weapon("Hellfire Rockets", 55, 0.85f, 25, 750));
    weapons.push_back(Weapon("Sonic Pulse", 24, 0.32f, 45, 600));
    weapons.push_back(Weapon("Crystal Shard Shot", 38, 0.42f, 35, 900));

    owned.push_back(true);
    owned.push_back(false);
    owned.push_back(false);
    owned.push_back(false);
    owned.push_back(false);

    for (int i = 0; i < (int)weapons.size(); i++)
    {
        initialAmmo.push_back(weapons[i].getAmmo());
        baseFireRates.push_back(weapons[i].getFireRate());
    }
}

void Hangar::selectPrevious()
{
    selectedIndex--;
    if (selectedIndex < 0)
    {
        selectedIndex = (int)weapons.size() - 1;
    }
}

void Hangar::selectNext()
{
    selectedIndex++;
    if (selectedIndex >= (int)weapons.size())
    {
        selectedIndex = 0;
    }
}

bool Hangar::buySelected(int& credits)
{
    if (owned[selectedIndex])
    {
        return false;
    }

    int price = weapons[selectedIndex].getCost();
    if (credits < price)
    {
        return false;
    }

    credits -= price;
    owned[selectedIndex] = true;
    equippedIndex = selectedIndex;
    restoreEquippedFireRate();
    return true;
}

bool Hangar::equipSelected()
{
    if (!owned[selectedIndex])
    {
        return false;
    }

    equippedIndex = selectedIndex;
    restoreEquippedFireRate();
    return true;
}

Weapon& Hangar::getEquippedWeapon()
{
    return weapons[equippedIndex];
}

const Weapon& Hangar::getEquippedWeapon() const
{
    return weapons[equippedIndex];
}

float Hangar::getEquippedBaseFireRate() const
{
    return baseFireRates[equippedIndex];
}

void Hangar::restoreEquippedFireRate()
{
    weapons[equippedIndex].setFireRate(baseFireRates[equippedIndex]);
}

void Hangar::resetAllAmmo()
{
    for (int i = 0; i < (int)weapons.size(); i++)
    {
        if (initialAmmo[i] > 0)
        {
            int missing = initialAmmo[i] - weapons[i].getAmmo();
            if (missing > 0)
            {
                weapons[i].reload(missing);
            }
        }
    }
}

int Hangar::getWeaponCount() const
{
    return (int)weapons.size();
}

const Weapon& Hangar::getWeapon(int index) const
{
    return weapons[index];
}

bool Hangar::isOwned(int index) const
{
    return owned[index];
}

int Hangar::getSelectedIndex() const
{
    return selectedIndex;
}

int Hangar::getEquippedIndex() const
{
    return equippedIndex;
}
