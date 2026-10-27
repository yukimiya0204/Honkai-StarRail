#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class WeAreWildfireTables : public lightconeTable {
public:
    WeAreWildfireTables();
    ~WeAreWildfireTables();

    void Inititalize(int* level) override;
    float getHealRateTables() const { return WeAreWildfire_HealRateTable.Get(); }
    float getMigrationRateTables() const { return WeAreWildfire_MigrationRateTable.Get(); }

private:
    LightconeTable WeAreWildfire_HealRateTable;
    LightconeTable WeAreWildfire_MigrationRateTable;
};
