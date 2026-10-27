#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class TodayIsAnotherPeacefulDayTables : public lightconeTable {
public:
    TodayIsAnotherPeacefulDayTables();
    ~TodayIsAnotherPeacefulDayTables();

    void Inititalize(int* level) override;
    float getDamagePerEnergyTables() const { return TodayIsAnotherPeacefulDay_DamagePerEnergyTable.Get(); }
    int getMaxStackValue() const { return maxStack; }

    int& getMaxStack() { return maxStack; }

private:
    LightconeTable TodayIsAnotherPeacefulDay_DamagePerEnergyTable;
    int maxStack = 160;
};
