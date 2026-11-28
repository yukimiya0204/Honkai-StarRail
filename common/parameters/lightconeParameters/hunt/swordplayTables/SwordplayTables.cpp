#include "SwordplayTables.h"

SwordplayTables::SwordplayTables() = default;
SwordplayTables::~SwordplayTables() = default;

void SwordplayTables::Inititalize(int* level)
{
    swordplay_DmgBoostTable.Initialize({0.08f, 0.10f, 0.12f, 0.14f, 0.16f}, *level);
}
