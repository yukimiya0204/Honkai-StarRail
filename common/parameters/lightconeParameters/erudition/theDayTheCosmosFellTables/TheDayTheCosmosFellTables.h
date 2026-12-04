#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : TheDayTheCosmosFellTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAtkBoostTables
// @func : Get
// @func : getCritDmgBoostTables

class TheDayTheCosmosFellTables : public lightconeTable {
public:
    TheDayTheCosmosFellTables();
    ~TheDayTheCosmosFellTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return theDayTheCosmosFell_AtkBoostTable.Get(); }
    float getCritDmgBoostTables() const { return theDayTheCosmosFell_CritDmgBoostTable.Get(); }

private:
    LightconeTable theDayTheCosmosFell_AtkBoostTable;
    LightconeTable theDayTheCosmosFell_CritDmgBoostTable;
};
