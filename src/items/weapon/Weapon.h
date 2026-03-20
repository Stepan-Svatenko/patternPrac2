#pragma once

#include "game/damage/Damage.h"

#include <string>
#include <iostream>

struct Weapon
{
    DamageCalc &dmg;
    int base;
    Weapon(DamageCalc &d, int b) : dmg(d), base(b) {}
    void hit()
    {
        std::cout << "[Weapon] damage = " << dmg.calc(base) << "\n";
    }
};