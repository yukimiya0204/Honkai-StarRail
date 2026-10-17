#pragma once

#include "../../../LightconeTable.h"

class InTheNightTables : public lightconeTable {
public:
    InTheNightTables();
    ~InTheNightTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return InTheNight_DmgBoostTable.Get(); }
    float getCritRateBoostTables() const { return InTheNight_CritRateBoostTable.Get(); }
    float getCritDmgBoostTables() const { return InTheNight_CritDmgBoostTable.Get(); }
    int getNewStacksValue() const { return NewStacks; }
    int getCurrentStacksValue() const { return CurrentStacks; }
    float getBasicAttackBoostValue() const { return basicAttackBoost; }
    float getSkillAttackBoostValue() const { return skillAttackBoost; }
    float getUltCritDmgBoostValue() const { return ultCritDmgBoost; }

    int& getNewStacks() { return NewStacks; }
    int& getCurrentStacks() { return CurrentStacks; }
    float& getBasicAttackBoost() { return basicAttackBoost; }
    float& getSkillAttackBoost() { return skillAttackBoost; }
    float& getUltCritDmgBoost() { return ultCritDmgBoost; }

private:
    TrajectoryTable InTheNight_DmgBoostTable;
    TrajectoryTable InTheNight_CritRateBoostTable;
    TrajectoryTable InTheNight_CritDmgBoostTable;
    int NewStacks = 0;
    int CurrentStacks = 0;
    float basicAttackBoost = 0;
    float skillAttackBoost = 0;
    float ultCritDmgBoost = 0;
};
