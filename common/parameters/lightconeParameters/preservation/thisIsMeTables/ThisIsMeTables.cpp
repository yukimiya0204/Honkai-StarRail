#include "ThisIsMeTables.h"

ThisIsMeTables::ThisIsMeTables() = default;
ThisIsMeTables::~ThisIsMeTables() = default;

void ThisIsMeTables::Inititalize(int* level)
{
    thisIsMe_DefBoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
    thisIsMe_MagnificationTable.Initialize({0.60f, 0.75f, 0.90f, 1.05f, 1.20f}, *level);
}
