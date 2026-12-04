#pragma once

#include "../../../CharacterTable.h"
//@class : SilvermaneSoldierTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAttackRate
// @func : getDefDownRate
// @func : getBaseRate

class SilvermaneSoldierTables : public CharacterTable {
public:
    SilvermaneSoldierTables() = default;
    ~SilvermaneSoldierTables() = default;
    void Inititalize(Status*) override {}

    float getAttackRate() const { return attackRate; }
    float getDefDownRate() const { return defDownRate; }
    float getBaseRate() const { return baseRate; }
private:
    float attackRate = 3.00f;
    float defDownRate = 0.50f;
    float baseRate = 1.00f;
};
