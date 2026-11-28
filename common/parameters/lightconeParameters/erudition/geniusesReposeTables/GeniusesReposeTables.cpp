#include "GeniusesReposeTables.h"

GeniusesReposeTables::GeniusesReposeTables() = default;
GeniusesReposeTables::~GeniusesReposeTables() = default;

void GeniusesReposeTables::Inititalize(int* level)
{
    geniusesRepose_AtkBoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
    geniusesRepose_CritDmgBoostTable.Initialize({0.24f, 0.30f, 0.36f, 0.42f, 0.48f}, *level);
}
