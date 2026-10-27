#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class NightOnTheMilkyWayTables : public lightconeTable {
public:
    NightOnTheMilkyWayTables();
    ~NightOnTheMilkyWayTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return NightOnTheMilkyWay_DmgBoostTable.Get(); }
    float getAttackBoostTables() const { return NightOnTheMilkyWay_AttackBoostTable.Get(); }
    int getNewStacksValue() const { return newStacks; }
    int getCurrentStacksValue() const { return currentStacks; }
    float getAttackBoostValue() const { return attackBoost; }
    float getDmgBoostValue() const { return dmgBoost; }

    int& getNewStacks() { return newStacks; }
    int& getCurrentStacks() { return currentStacks; }
    float& getAttackBoost() { return attackBoost; }
    float& getDmgBoost() { return dmgBoost; }

private:
    LightconeTable NightOnTheMilkyWay_DmgBoostTable;
    LightconeTable NightOnTheMilkyWay_AttackBoostTable;
    int newStacks = 0;
    int currentStacks = 0;
    float attackBoost = 0;
    float dmgBoost = 0;
};
