#include "MemoriesOfThePastTables.h"

MemoriesOfThePastTables::MemoriesOfThePastTables() = default;
MemoriesOfThePastTables::~MemoriesOfThePastTables() = default;

void MemoriesOfThePastTables::Inititalize(int* level)
{
    memoriesOfThePast_BreakEffectTable.Initialize({0.28f, 0.35f, 0.42f, 0.49f, 0.56f}, *level);
    memoriesOfThePast_EPTable.Initialize({4.0f, 5.0f, 6.0f, 7.0f, 8.0f}, *level);
}
