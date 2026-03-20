#pragma once

#include <string>

struct Player
{
    virtual std::string stats() = 0;
    virtual ~Player() = default;
};

struct BasePlayer : Player
{
    std::string stats() override { return "HP:100 ATK:10"; }
};

struct ArmorDecorator : Player
{
    Player &p;
    ArmorDecorator(Player &p) : p(p) {}
    std::string stats() override { return p.stats() + " DEF:+20"; }
};

struct FireDecorator : Player
{
    Player &p;
    FireDecorator(Player &p) : p(p) {}
    std::string stats() override { return p.stats() + " FIRE:+15"; }
};
