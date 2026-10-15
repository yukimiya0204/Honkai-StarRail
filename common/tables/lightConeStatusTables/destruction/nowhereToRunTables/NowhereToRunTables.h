#pragma once

#include "../../../LightConeTable.h"

class NowhereToRunTables : public LightConeTable {
public:
    NowhereToRunTables();
    ~NowhereToRunTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return NowhereToRun_AtkBoostTable.Get(); }
    float getHealMultiplierTables() const { return NowhereToRun_HealMultiplierTable.Get(); }

private:
    TrajectoryTable NowhereToRun_AtkBoostTable;
    TrajectoryTable NowhereToRun_HealMultiplierTable;
};
