#include "ConcertForTwoTables.h"

ConcertForTwoTables::ConcertForTwoTables() = default;
ConcertForTwoTables::~ConcertForTwoTables() = default;

void ConcertForTwoTables::Inititalize(int* level)
{
    ConcertForTwo_DefBoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
    ConcertForTwo_DmgBoostTable.Initialize({0.04f, 0.05f, 0.06f, 0.07f, 0.08f}, *level);
}
