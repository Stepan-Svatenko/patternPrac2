#pragma once

#include "items/Item.h"

struct Bag : Item
{
    std::string name;
    std::vector<std::unique_ptr<Item>> items;
    Bag(std::string n) : name(n) {}
    void add(std::unique_ptr<Item> i) { items.push_back(std::move(i)); }
    void show(int d = 0) override
    {
        std::cout << pad(d) << "[" << name << "]\n";
        for (auto &i : items)
            i->show(d + 1);
    }
};