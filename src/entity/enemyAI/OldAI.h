#pragma once

#include <iostream>

struct OldEnemyAI
{ // сторонній клас — не змінюємо
    void attack() { std::cout << "[OldEnemyAI] attack!\n"; }
};