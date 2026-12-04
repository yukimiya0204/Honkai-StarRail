#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : NightOnTheMilkyWayTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDmgBoostTables
// @func : Get
// @func : getAttackBoostTables
// @func : getNewStacksValue
// @func : getCurrentStacksValue
// @func : getAttackBoostValue
// @func : getDmgBoostValue
// @func : getNewStacks
// @func : getCurrentStacks
// @func : getAttackBoost
// @func : getDmgBoost

class NightOnTheMilkyWayTables : public lightconeTable {
public:
    NightOnTheMilkyWayTables();
    ~NightOnTheMilkyWayTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return nightOnTheMilkyWay_DmgBoostTable.Get(); }
    float getAttackBoostTables() const { return nightOnTheMilkyWay_AttackBoostTable.Get(); }
    int getNewStacksValue() const { return newStacks; }
    int getCurrentStacksValue() const { return currentStacks; }
    float getAttackBoostValue() const { return attackBoost; }
    float getDmgBoostValue() const { return dmgBoost; }

    int& getNewStacks() { return newStacks; }
    int& getCurrentStacks() { return currentStacks; }
    float& getAttackBoost() { return attackBoost; }
    float& getDmgBoost() { return dmgBoost; }

private:
    LightconeTable nightOnTheMilkyWay_DmgBoostTable;
    LightconeTable nightOnTheMilkyWay_AttackBoostTable;
    int newStacks = 0;
    int currentStacks = 0;
    float attackBoost = 0;
    float dmgBoost = 0;
};
