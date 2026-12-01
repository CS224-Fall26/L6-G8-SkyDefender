// File: Hangar.hpp | Module: Feature #7 - Weapons Hangar (Proposal)
// Author: Arjun (Student ID: 11799 | GitHub: Arjun-Meghwar)

#ifndef HANGAR_HPP
#define HANGAR_HPP

#include <vector>
#include <string>
#include "Weapon.hpp"

class Hangar
{
private:
    std::vector<Weapon> weapons;
    std::vector<bool> owned;
    std::vector<int> initialAmmo;
    std::vector<float> baseFireRates;

    int selectedIndex;
    int equippedIndex;

public:
    Hangar();

    void selectPrevious();
    void selectNext();

    bool buySelected(int& credits);
    bool equipSelected();

    Weapon& getEquippedWeapon();
    const Weapon& getEquippedWeapon() const;
    float getEquippedBaseFireRate() const;
    void restoreEquippedFireRate();
    void resetAllAmmo();

    int getWeaponCount() const;
    const Weapon& getWeapon(int index) const;
    bool isOwned(int index) const;
    int getSelectedIndex() const;
    int getEquippedIndex() const;
};

#endif
