#pragma once

#include "../../../CharacterTable.h"
//@class : SilvermaneGunnerTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAttackRate
// @func : getBaseRate
// @func : getBleedRate

class SilvermaneGunnerTables : public CharacterTable {
public:
    SilvermaneGunnerTables() = default;
    ~SilvermaneGunnerTables() = default;
    void Inititalize(Status*) override {}

    float getAttackRate() const { return attackRate; }
    float getBaseRate() const { return baseRate; }
    float getBleedRate() const { return bleedRate; }
private:
    float attackRate = 3.00f;
    float baseRate = 1.00f;
    float bleedRate = 0.15f;
};
