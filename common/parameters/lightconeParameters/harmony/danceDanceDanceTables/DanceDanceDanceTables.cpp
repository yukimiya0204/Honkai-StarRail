#include "DanceDanceDanceTables.h"

DanceDanceDanceTables::DanceDanceDanceTables() = default;
DanceDanceDanceTables::~DanceDanceDanceTables() = default;

void DanceDanceDanceTables::Inititalize(int* level)
{
    danceDanceDance_AdvanceRateTable.Initialize({0.16f, 0.18f, 0.20f, 0.22f, 0.24f}, *level);
}
