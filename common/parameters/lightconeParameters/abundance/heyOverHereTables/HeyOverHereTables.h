#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class HeyOverHereTables : public lightconeTable {
public:
    HeyOverHereTables();
    ~HeyOverHereTables();

    void Inititalize(int* level) override;
    float getHpRateTables() const { return HeyOverHere_HpRateTable.Get(); }
    float getHealingBoostTables() const { return HeyOverHere_HealingBoostTable.Get(); }

private:
    LightconeTable HeyOverHere_HpRateTable;
    LightconeTable HeyOverHere_HealingBoostTable;
};
