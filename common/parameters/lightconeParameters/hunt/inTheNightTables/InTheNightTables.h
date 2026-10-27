#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class InTheNightTables : public lightconeTable {
public:
    InTheNightTables();
    ~InTheNightTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return InTheNight_DmgBoostTable.Get(); }
    float getCritRateBoostTables() const { return InTheNight_CritRateBoostTable.Get(); }
    float getCritDmgBoostTables() const { return InTheNight_CritDmgBoostTable.Get(); }
    int getNewStacksValue() const { return newStacks; }
    int getCurrentStacksValue() const { return currentStacks; }
    float getBasicAttackBoostValue() const { return getDmgBoostTables(); }
    float getSkillAttackBoostValue() const { return getDmgBoostTables(); }
    float getUltCritDmgBoostValue() const { return getCritDmgBoostTables(); }

    int& getNewStacks() { return newStacks; }
    int& getCurrentStacks() { return currentStacks; }
    float getBasicAttackBoost() const { return getDmgBoostTables(); }
    float getSkillAttackBoost() const { return getDmgBoostTables(); }
    float getUltCritDmgBoost() const { return getCritDmgBoostTables(); }

private:
    const LightconeTable InTheNight_DmgBoostTable;
    const LightconeTable InTheNight_CritRateBoostTable;
    const LightconeTable InTheNight_CritDmgBoostTable;
    int newStacks = 0;
    int currentStacks = 0;
};
