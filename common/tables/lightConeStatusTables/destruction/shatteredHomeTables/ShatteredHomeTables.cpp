#include "ShatteredHomeTables.h"

ShatteredHomeTables::ShatteredHomeTables() = default;
ShatteredHomeTables::~ShatteredHomeTables() = default;

void ShatteredHomeTables::Inititalize(int* level)
{
    ShatteredHome_DmgBoostTable.Initialize({0.20f, 0.25f, 0.30f, 0.35f, 0.40f}, *level);
}
