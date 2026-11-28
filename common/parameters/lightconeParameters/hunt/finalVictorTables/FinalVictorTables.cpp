#include "FinalVictorTables.h"

FinalVictorTables::FinalVictorTables() = default;
FinalVictorTables::~FinalVictorTables() = default;

void FinalVictorTables::Inititalize(int* level)
{
    finalVictor_AtkBoostTable.Initialize({0.12f, 0.14f, 0.16f, 0.18f, 0.20f}, *level);
    finalVictor_CritDmgBoostTable.Initialize({0.08f, 0.09f, 0.10f, 0.11f, 0.12f}, *level);
}
