#include <iostream>
#include <vector>
#include <memory>
#include <map>
#include <string>

struct TreeType
{
    std::string color, texture;
};

struct TreeFactory
{
    std::map<std::string, TreeType> cache;
    const TreeType &get(const std::string &color, const std::string &tex)
    {
        auto key = color + tex;
        if (!cache.count(key))
        {
            cache[key] = {color, tex};
            std::cout << "  [Flyweight] new TreeType: " << color << "\n";
        }
        return cache[key];
    }
};

struct Tree
{
    int x, y;
    const TreeType &type;
    void draw()
    {
        std::cout << "  Tree(" << type.color << ") at " << x << "," << y << "\n";
    }
};

struct Level
{
    virtual void play() = 0;
    virtual ~Level() = default;
};

struct RealLevel : Level
{
    RealLevel() { std::cout << "  [RealLevel] loading assets...\n"; }
    void play() override { std::cout << "  [RealLevel] playing!\n"; }
};

struct LevelProxy : Level
{
    std::unique_ptr<RealLevel> real;
    void play() override
    {
        if (!real)
            real = std::make_unique<RealLevel>();
        real->play();
    }
};

// ─────────────────────────────────────────────────────────────
// MAIN
// ─────────────────────────────────────────────────────────────
void section(const std::string &name)
{
    std::cout << "\n=== " << name << " ===\n";
}

#include "entity/character/Character.h"
#include "game/damage/Damage.h"
#include "items/weapon/Weapon.h"
#include "items/equipment/Equipment.h"
#include "entity/player/Player.h"
#include "game/core/Core.h"

int main()
{
    // 1. Adapter
    section("1. ADAPTER");
    EnemyAdapter enemy;
    enemy.move();

    // 2. Bridge
    section("2. BRIDGE");
    NormalDamage nd;
    CritDamage cd;
    Weapon sword(nd, 30);
    sword.hit(); // 30
    Weapon axe(cd, 30);
    axe.hit(); // 60

    // 3. Composite
    section("3. COMPOSITE");
    Bag chest("Chest");
    chest.add(std::make_unique<Loot>("Gold Coin"));
    auto inner = std::make_unique<Bag>("Pouch");
    inner->add(std::make_unique<Loot>("Health Potion"));
    inner->add(std::make_unique<Loot>("Mana Potion"));
    chest.add(std::move(inner));
    chest.show();

    // 4. Decorator
    section("4. DECORATOR");
    BasePlayer base;
    ArmorDecorator armored(base);
    FireDecorator fiery(armored);
    std::cout << fiery.stats() << "\n";

    // 5. Facade
    section("5. FACADE");
    GameSession session;
    session.start();

    // 6. Flyweight
    section("6. FLYWEIGHT");
    TreeFactory factory;
    std::vector<Tree> forest = {
        {0, 0, factory.get("green", "oak")},
        {5, 3, factory.get("green", "oak")}, // cached
        {10, 7, factory.get("brown", "pine")},
    };
    for (auto &t : forest)
        t.draw();
    std::cout << "  TypeObjects in memory: " << factory.cache.size()
              << " (trees: " << forest.size() << ")\n";

    // 7. Proxy
    section("7. PROXY");
    LevelProxy level;
    std::cout << "  Proxy created — level not loaded yet\n";
    level.play();
    level.play();

    std::cout << "\n";
}