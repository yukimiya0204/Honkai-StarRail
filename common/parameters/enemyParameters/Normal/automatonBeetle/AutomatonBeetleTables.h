#pragma once

#include "../../../CharacterTable.h"
//@class : AutomatonBeetleTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAttackRate

class AutomatonBeetleTables : public CharacterTable {
public:
    AutomatonBeetleTables() = default;
    ~AutomatonBeetleTables() = default;
    void Inititalize(Status*) override {}

    float getAttackRate() const { return attackRate; }
private:
    float attackRate = 3.00f;
};
