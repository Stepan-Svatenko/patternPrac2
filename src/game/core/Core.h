#pragma once

#include <iostream>

// FACADE

struct Engine
{
    void init() { std::cout << "  Engine ready\n"; }
};
struct Map
{
    void load() { std::cout << "  Map loaded\n"; }
};
struct Audio
{
    void play() { std::cout << "  Music started\n"; }
};

struct GameSession
{
    void start()
    {
        Engine e;
        e.init();
        Map m;
        m.load();
        Audio a;
        a.play();
        std::cout << "  >> Game started!\n";
    }
};