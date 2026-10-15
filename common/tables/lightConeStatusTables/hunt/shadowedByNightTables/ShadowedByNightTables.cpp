#include "ShadowedByNightTables.h"

ShadowedByNightTables::ShadowedByNightTables() = default;
ShadowedByNightTables::~ShadowedByNightTables() = default;

void ShadowedByNightTables::Inititalize(int* level)
{
    ShadowedByNight_BreakEffectTable.Initialize({0.28f, 0.35f, 0.42f, 0.49f, 0.56f}, *level);
    ShadowedByNight_SpdBoostTable.Initialize({0.08f, 0.09f, 0.10f, 0.11f, 0.12f}, *level);
}
