#pragma once

#include "../../../LightConeTable.h"

class NightOnTheMilkyWayTables : public LightConeTable {
public:
    NightOnTheMilkyWayTables();
    ~NightOnTheMilkyWayTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return NightOnTheMilkyWay_DmgBoostTable.Get(); }
    float getAttackBoostTables() const { return NightOnTheMilkyWay_AttackBoostTable.Get(); }
    int getNewStacksValue() const { return NewStacks; }
    int getCurrentStacksValue() const { return CurrentStacks; }
    float getAttackBoostValue() const { return AttackBoost; }
    float getDmgBoostValue() const { return DmgBoost; }

    int& getNewStacks() { return NewStacks; }
    int& getCurrentStacks() { return CurrentStacks; }
    float& getAttackBoost() { return AttackBoost; }
    float& getDmgBoost() { return DmgBoost; }

private:
    TrajectoryTable NightOnTheMilkyWay_DmgBoostTable;
    TrajectoryTable NightOnTheMilkyWay_AttackBoostTable;
    int NewStacks = 0;
    int CurrentStacks = 0;
    float AttackBoost = 0;
    float DmgBoost = 0;
};
