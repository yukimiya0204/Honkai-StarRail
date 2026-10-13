#pragma once

#include "../../LightConeTable.h"
class TrendOfTheUniversalMarketTables : public LightConeTable {
public:
    TrendOfTheUniversalMarketTables();
    ~TrendOfTheUniversalMarketTables();

    void Inititalize(int* level) override;
    
    TrajectoryTable TrendOfTheUniversalMarket_DefBoostTable;
    TrajectoryTable TrendOfTheUniversalMarket_BurnDamageTable;
    TrajectoryTable TrendOfTheUniversalMarket_BaseRateTable;
};

