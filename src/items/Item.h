#include <string>
#include <iostream>

struct Item
{
    virtual void show(int d = 0) = 0;
    virtual ~Item() = default;

protected:
    std::string pad(int d) { return std::string(d * 2, ' '); }
};

struct Loot : Item
{
    std::string name;
    Loot(std::string n) : name(n) {}
    void show(int d = 0) override { std::cout << pad(d) << "- " << name << "\n"; }
};