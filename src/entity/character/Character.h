#pragma once

#include "entity/enemyAI/OldAI.h"

struct Character
{
    virtual void move() = 0;
    virtual ~Character() = default;
};

// 1. ADAPTER
struct EnemyAdapter : Character
{
    OldEnemyAI ai;
    void move() override { ai.attack(); }
};