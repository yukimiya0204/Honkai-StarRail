#pragma once

#include "../../LightconeParameterTable.h"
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
    LightconeTable TheSeriousnessOfBreakfast_DmgBoostTable;
    LightconeTable TheSeriousnessOfBreakfast_AtkBoostTable;
    int stackCount = 0;
};
