#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : NowhereToRunTables :
//
//@class : detail
// @@
//
//@class public
// @func : getAtkBoostTables
// @func : Get
// @func : getHealMultiplierTables

class NowhereToRunTables : public lightconeTable {
public:
    NowhereToRunTables();
    ~NowhereToRunTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return nowhereToRun_AtkBoostTable.Get(); }
    float getHealMultiplierTables() const { return nowhereToRun_HealMultiplierTable.Get(); }

private:
    LightconeTable nowhereToRun_AtkBoostTable;
    LightconeTable nowhereToRun_HealMultiplierTable;
};
