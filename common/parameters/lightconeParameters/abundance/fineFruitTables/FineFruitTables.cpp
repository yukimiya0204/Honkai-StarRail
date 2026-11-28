#include "FineFruitTables.h"

FineFruitTables::FineFruitTables() = default;
FineFruitTables::~FineFruitTables() = default;

void FineFruitTables::Inititalize(int* level)
{
    fineFruit_EPTable.Initialize({6.0f, 7.5f, 9.0f, 10.5f, 12.0f}, *level);
}
