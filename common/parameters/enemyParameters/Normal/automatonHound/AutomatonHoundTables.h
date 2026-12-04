#pragma once

#include "../../../CharacterTable.h"
//@class : AutomatonHoundTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAttackRate
// @func : getHealRate

class AutomatonHoundTables : public CharacterTable {
public:
    AutomatonHoundTables() = default;
    ~AutomatonHoundTables() = default;
    void Inititalize(Status*) override {}

    float getAttackRate() const { return attackRate; }
    float getHealRate() const { return healRate; }
private:
    float attackRate = 2.50f;
    float healRate = 0.25f;
};
