#pragma once

#include "../../../CharacterTable.h"
//@class : SilvermaneCannoneerTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAttackRate
// @func : getAdjacentAttackRate
// @func : getFollowUpRate
// @func : getAdjacentFollowUpRate

class SilvermaneCannoneerTables : public CharacterTable {
public:
    SilvermaneCannoneerTables() = default;
    ~SilvermaneCannoneerTables() = default;
    void Inititalize(Status*) override {}

    float getAttackRate() const { return attackRate; }
    float getAdjacentAttackRate() const { return adjacentAttackRate; }
    float getFollowUpRate() const { return followUpRate; }
    float getAdjacentFollowUpRate() const { return adjacentFollowUpRate; }
private:
    float attackRate = 1.30f;
    float  adjacentAttackRate = 1.00f;
    float followUpRate = 2.20f;
    float adjacentFollowUpRate = 1.50f;

};
