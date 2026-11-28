#include "PoisedToBloomTables.h"

PoisedToBloomTables::PoisedToBloomTables() = default;
PoisedToBloomTables::~PoisedToBloomTables() = default;

void PoisedToBloomTables::Inititalize(int* level)
{
    poisedToBloom_AtkBoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
    poisedToBloom_CritDmgBoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
}
