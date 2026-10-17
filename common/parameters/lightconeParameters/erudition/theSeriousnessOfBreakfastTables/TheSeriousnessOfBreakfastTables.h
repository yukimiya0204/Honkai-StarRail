#pragma once

#include "../../../LightconeTable.h"

class TheSeriousnessOfBreakfastTables : public lightconeTable {
public:
    TheSeriousnessOfBreakfastTables();
    ~TheSeriousnessOfBreakfastTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return TheSeriousnessOfBreakfast_DmgBoostTable.Get(); }
    float getAtkBoostTables() const { return TheSeriousnessOfBreakfast_AtkBoostTable.Get(); }
    int getStackCountValue() const { return stackCount; }

    int& getStackCount() { return stackCount; }

private:
    TrajectoryTable TheSeriousnessOfBreakfast_DmgBoostTable;
    TrajectoryTable TheSeriousnessOfBreakfast_AtkBoostTable;
    int stackCount = 0;
};
