#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : TrendOfTheUniversalMarketTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDefBoostTables
// @func : Get
// @func : getBurnDamageTables
// @func : getBaseRateTables

class TrendOfTheUniversalMarketTables : public lightconeTable {
public:
    TrendOfTheUniversalMarketTables();
    ~TrendOfTheUniversalMarketTables();

    void Inititalize(int* level) override;
    float getDefBoostTables() const { return trendOfTheUniversalMarket_DefBoostTable.Get(); }
    float getBurnDamageTables() const { return trendOfTheUniversalMarket_BurnDamageTable.Get(); }
    float getBaseRateTables() const { return trendOfTheUniversalMarket_BaseRateTable.Get(); }

private:
    LightconeTable trendOfTheUniversalMarket_DefBoostTable;
    LightconeTable trendOfTheUniversalMarket_BurnDamageTable;
    LightconeTable trendOfTheUniversalMarket_BaseRateTable;
};
