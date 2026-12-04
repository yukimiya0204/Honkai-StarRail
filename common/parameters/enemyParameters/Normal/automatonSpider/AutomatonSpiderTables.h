#pragma once

#include "../../../CharacterTable.h"
//@class : AutomatonSpiderTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAttackRate
// @func : getExplosionRate
// @func : getAdjacentExplosionRate
// @func : getAdjacentToughnessRate

class AutomatonSpiderTables : public CharacterTable {
public:
    AutomatonSpiderTables() = default;
    ~AutomatonSpiderTables() = default;
    void Inititalize(Status*) override {}

    float getAttackRate() const { return attackRate; }
    float getExplosionRate() const { return explosionRate; }
    float getAdjacentExplosionRate() const { return adjacentExplosionRate; }
    float getAdjacentToughnessRate() const { return adjacentToughnessRate; }

private:
    float attackRate = 2.50f;
    float explosionRate = 2.00f;
    float adjacentExplosionRate = 1.20f;
    float adjacentToughnessRate = 20.0f;
};
