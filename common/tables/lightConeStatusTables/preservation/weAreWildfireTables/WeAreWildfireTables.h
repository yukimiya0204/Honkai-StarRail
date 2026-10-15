#pragma once

#include "../../../LightConeTable.h"

class WeAreWildfireTables : public LightConeTable {
public:
    WeAreWildfireTables();
    ~WeAreWildfireTables();

    void Inititalize(int* level) override;
    float getHealRateTables() const { return WeAreWildfire_HealRateTable.Get(); }
    float getMigrationRateTables() const { return WeAreWildfire_MigrationRateTable.Get(); }

private:
    TrajectoryTable WeAreWildfire_HealRateTable;
    TrajectoryTable WeAreWildfire_MigrationRateTable;
};
