#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : FinalVictorTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAtkBoostTables
// @func : Get
// @func : getCritDmgBoostTables
// @func : getMaxStackCountValue
// @func : getMaxStackCount

class FinalVictorTables : public lightconeTable {
public:
    FinalVictorTables();
    ~FinalVictorTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return finalVictor_AtkBoostTable.Get(); }
    float getCritDmgBoostTables() const { return finalVictor_CritDmgBoostTable.Get(); }
    int getMaxStackCountValue() const { return maxStackCount; }

    int& getMaxStackCount() { return maxStackCount; }

private:
    LightconeTable finalVictor_AtkBoostTable;
    LightconeTable finalVictor_CritDmgBoostTable;
    int maxStackCount = 4;
};
