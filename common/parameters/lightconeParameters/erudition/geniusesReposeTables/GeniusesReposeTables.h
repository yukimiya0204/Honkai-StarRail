#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : GeniusesReposeTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAtkBoostTables
// @func : Get
// @func : getCritDmgBoostTables

class GeniusesReposeTables : public lightconeTable {
public:
    GeniusesReposeTables();
    ~GeniusesReposeTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return geniusesRepose_AtkBoostTable.Get(); }
    float getCritDmgBoostTables() const { return geniusesRepose_CritDmgBoostTable.Get(); }

private:
    LightconeTable geniusesRepose_AtkBoostTable;
    LightconeTable geniusesRepose_CritDmgBoostTable;
};
