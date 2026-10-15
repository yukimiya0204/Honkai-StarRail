#include "ResolutionShinesAsPearlsOfSweatTables.h"

ResolutionShinesAsPearlsOfSweatTables::ResolutionShinesAsPearlsOfSweatTables() = default;
ResolutionShinesAsPearlsOfSweatTables::~ResolutionShinesAsPearlsOfSweatTables() = default;

void ResolutionShinesAsPearlsOfSweatTables::Inititalize(int* level)
{
    ResolutionShinesAsPearlsOfSweat_DefDownBoostTable.Initialize({0.12f, 0.13f, 0.14f, 0.15f, 0.16f}, *level);
    ResolutionShinesAsPearlsOfSweat_BaseRateTable.Initialize({0.60f, 0.70f, 0.80f, 0.90f, 1.00f}, *level);
}
