#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : TodayIsAnotherPeacefulDayTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDamagePerEnergyTables
// @func : Get
// @func : getMaxStackValue
// @func : getMaxStack

class TodayIsAnotherPeacefulDayTables : public lightconeTable {
public:
    TodayIsAnotherPeacefulDayTables();
    ~TodayIsAnotherPeacefulDayTables();

    void Inititalize(int* level) override;
    float getDamagePerEnergyTables() const { return todayIsAnotherPeacefulDay_DamagePerEnergyTable.Get(); }
    int getMaxStackValue() const { return maxStack; }

    int& getMaxStack() { return maxStack; }

private:
    LightconeTable todayIsAnotherPeacefulDay_DamagePerEnergyTable;
    int maxStack = 160;
};
