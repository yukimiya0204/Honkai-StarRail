#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : HeyOverHereTables :
//
//@class : detail
// @@


class HeyOverHereTables : public lightconeTable {
public:
    HeyOverHereTables();
    ~HeyOverHereTables();

    void Inititalize(int* level) override;
    float getHpRateTables() const { return heyOverHere_HpRateTable.Get(); }
    float getHealingBoostTables() const { return heyOverHere_HealingBoostTable.Get(); }

private:
    LightconeTable heyOverHere_HpRateTable;
    LightconeTable heyOverHere_HealingBoostTable;
};
