#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : WeAreWildfireTables :
//
//@class : detail
// @@
//
//@class public
// @func : getHealRateTables
// @func : Get
// @func : getMigrationRateTables

class WeAreWildfireTables : public lightconeTable {
public:
    WeAreWildfireTables();
    ~WeAreWildfireTables();

    void Inititalize(int* level) override;
    float getHealRateTables() const { return weAreWildfire_HealRateTable.Get(); }
    float getMigrationRateTables() const { return weAreWildfire_MigrationRateTable.Get(); }

private:
    LightconeTable weAreWildfire_HealRateTable;
    LightconeTable weAreWildfire_MigrationRateTable;
};
