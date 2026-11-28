#include "MutualDemiseTables.h"

MutualDemiseTables::MutualDemiseTables() = default;
MutualDemiseTables::~MutualDemiseTables() = default;

void MutualDemiseTables::Inititalize(int* level)
{
    mutualDemise_CritRateTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
}
