#pragma once

#include "../../../LightConeTable.h"

class TodayIsAnotherPeacefulDayTables : public LightConeTable {
public:
    TodayIsAnotherPeacefulDayTables();
    ~TodayIsAnotherPeacefulDayTables();

    void Inititalize(int* level) override;
    float getDamagePerEnergyTables() const { return TodayIsAnotherPeacefulDay_DamagePerEnergyTable.Get(); }
    int getMaxStackValue() const { return maxStack; }

    int& getMaxStack() { return maxStack; }

private:
    TrajectoryTable TodayIsAnotherPeacefulDay_DamagePerEnergyTable;
    int maxStack = 160;
};
