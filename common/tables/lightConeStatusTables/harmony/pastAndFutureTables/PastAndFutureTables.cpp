#include "PastAndFutureTables.h"

PastAndFutureTables::PastAndFutureTables() = default;
PastAndFutureTables::~PastAndFutureTables() = default;

void PastAndFutureTables::Inititalize(int* level)
{
    PastAndFuture_DmgBoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
}
