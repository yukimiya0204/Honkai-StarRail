#pragma once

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
    TrajectoryTable TrendOfTheUniversalMarket_DefBoostTable;
    TrajectoryTable TrendOfTheUniversalMarket_BurnDamageTable;
    TrajectoryTable TrendOfTheUniversalMarket_BaseRateTable;
};
