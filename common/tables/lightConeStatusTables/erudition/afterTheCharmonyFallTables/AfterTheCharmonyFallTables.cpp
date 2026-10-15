#include "AfterTheCharmonyFallTables.h"

AfterTheCharmonyFallTables::AfterTheCharmonyFallTables() = default;
AfterTheCharmonyFallTables::~AfterTheCharmonyFallTables() = default;

void AfterTheCharmonyFallTables::Inititalize(int* level)
{
    AfterTheCharmonyFall_BreakEffectTable.Initialize({0.28f, 0.35f, 0.42f, 0.49f, 0.56f}, *level);
    AfterTheCharmonyFall_SpdBoostTable.Initialize({0.08f, 0.10f, 0.12f, 0.14f, 0.16f}, *level);
}
