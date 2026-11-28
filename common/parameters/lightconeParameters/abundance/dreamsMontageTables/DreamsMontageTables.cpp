#include "DreamsMontageTables.h"

DreamsMontageTables::DreamsMontageTables() = default;
DreamsMontageTables::~DreamsMontageTables() = default;

void DreamsMontageTables::Inititalize(int* level)
{
    dreamsMontage_SpdRateTable.Initialize({0.08f, 0.09f, 0.10f, 0.11f, 0.12f}, *level);
    dreamsMontage_EPTable.Initialize({3.0f, 3.5f, 4.0f, 4.5f, 5.0f}, *level);
    ableCount = maxAbleCount;
}
