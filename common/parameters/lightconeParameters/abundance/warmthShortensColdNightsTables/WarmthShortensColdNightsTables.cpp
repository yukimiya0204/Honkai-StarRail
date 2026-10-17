#include "WarmthShortensColdNightsTables.h"

WarmthShortensColdNightsTables::WarmthShortensColdNightsTables() = default;
WarmthShortensColdNightsTables::~WarmthShortensColdNightsTables() = default;

void WarmthShortensColdNightsTables::Inititalize(int* level)
{
    WarmthShortensColdNights_HpRateTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
    WarmthShortensColdNights_HealRateTable.Initialize({0.02f, 0.025f, 0.03f, 0.035f, 0.04f}, *level);
}
