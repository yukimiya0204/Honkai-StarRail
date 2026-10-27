#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class NowhereToRunTables : public lightconeTable {
public:
    NowhereToRunTables();
    ~NowhereToRunTables();

    void Inititalize(int* level) override;
    float getAtkBoostTables() const { return NowhereToRun_AtkBoostTable.Get(); }
    float getHealMultiplierTables() const { return NowhereToRun_HealMultiplierTable.Get(); }

private:
    LightconeTable NowhereToRun_AtkBoostTable;
    LightconeTable NowhereToRun_HealMultiplierTable;
};
