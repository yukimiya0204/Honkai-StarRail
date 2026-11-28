#include "IndeliblePromiseTables.h"

IndeliblePromiseTables::IndeliblePromiseTables() = default;
IndeliblePromiseTables::~IndeliblePromiseTables() = default;

void IndeliblePromiseTables::Inititalize(int* level)
{
    indeliblePromise_BreakEffectTable.Initialize({0.28f, 0.35f, 0.42f, 0.49f, 0.56f}, *level);
    indeliblePromise_CritRateBoostTable.Initialize({0.15f, 0.1875f, 0.225f, 0.2625f, 0.30f}, *level);
}
