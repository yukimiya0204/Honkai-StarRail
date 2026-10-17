#pragma once

#include "../../../LightconeTable.h"

class HeyOverHereTables : public lightconeTable {
public:
    HeyOverHereTables();
    ~HeyOverHereTables();

    void Inititalize(int* level) override;
    float getHpRateTables() const { return HeyOverHere_HpRateTable.Get(); }
    float getHealingBoostTables() const { return HeyOverHere_HealingBoostTable.Get(); }

private:
    TrajectoryTable HeyOverHere_HpRateTable;
    TrajectoryTable HeyOverHere_HealingBoostTable;
};
