#include "TrendOfTheUniversalMarketTables.h"

TrendOfTheUniversalMarketTables::TrendOfTheUniversalMarketTables() = default;
TrendOfTheUniversalMarketTables::~TrendOfTheUniversalMarketTables() = default;

void TrendOfTheUniversalMarketTables::Inititalize(int* level)
{
    TrendOfTheUniversalMarket_DefBoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
    TrendOfTheUniversalMarket_BurnDamageTable.Initialize({0.40f, 0.50f, 0.60f, 0.70f, 0.80f}, *level);
    TrendOfTheUniversalMarket_BaseRateTable.Initialize({1.0f, 1.05f, 1.10f, 1.15f, 1.20f}, *level);
}
