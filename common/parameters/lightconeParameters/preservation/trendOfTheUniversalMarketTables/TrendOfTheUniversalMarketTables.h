#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class TrendOfTheUniversalMarketTables : public lightconeTable {
public:
    TrendOfTheUniversalMarketTables();
    ~TrendOfTheUniversalMarketTables();

    void Inititalize(int* level) override;
    float getDefBoostTables() const { return TrendOfTheUniversalMarket_DefBoostTable.Get(); }
    float getBurnDamageTables() const { return TrendOfTheUniversalMarket_BurnDamageTable.Get(); }
    float getBaseRateTables() const { return TrendOfTheUniversalMarket_BaseRateTable.Get(); }

private:
    LightconeTable TrendOfTheUniversalMarket_DefBoostTable;
    LightconeTable TrendOfTheUniversalMarket_BurnDamageTable;
    LightconeTable TrendOfTheUniversalMarket_BaseRateTable;
};
