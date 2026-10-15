#include "MakeTheWorldClamorTables.h"

MakeTheWorldClamorTables::MakeTheWorldClamorTables() = default;
MakeTheWorldClamorTables::~MakeTheWorldClamorTables() = default;

void MakeTheWorldClamorTables::Inititalize(int* level)
{
    MakeTheWorldClamor_EPTable.Initialize({20.0f, 23.0f, 26.0f, 29.0f, 32.0f}, *level);
    MakeTheWorldClamor_UltDmgBoostTable.Initialize({0.32f, 0.40f, 0.48f, 0.56f, 0.64f}, *level);
}
