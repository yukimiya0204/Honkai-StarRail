#include "MultiplicationTables.h"

MultiplicationTables::MultiplicationTables() = default;
MultiplicationTables::~MultiplicationTables() = default;

void MultiplicationTables::Inititalize(int* level)
{
    multiplication_ActionPointsTable.Initialize({0.12f, 0.14f, 0.16f, 0.18f, 0.20f}, *level);
}
