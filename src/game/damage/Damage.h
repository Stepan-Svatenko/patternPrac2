// BRIDGE
#pragma once

struct DamageCalc
{
    virtual int calc(int base) = 0;
    virtual ~DamageCalc() = default;
};
struct NormalDamage : DamageCalc
{
    int calc(int b) override { return b; }
};
struct CritDamage : DamageCalc
{
    int calc(int b) override { return b * 2; }
};