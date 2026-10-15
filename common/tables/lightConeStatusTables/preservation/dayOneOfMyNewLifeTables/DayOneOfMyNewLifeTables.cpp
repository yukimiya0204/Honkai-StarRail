#include "DayOneOfMyNewLifeTables.h"

DayOneOfMyNewLifeTables::DayOneOfMyNewLifeTables() = default;
DayOneOfMyNewLifeTables::~DayOneOfMyNewLifeTables() = default;

void DayOneOfMyNewLifeTables::Inititalize(int* level)
{
    DayOneOfMyNewLife_DefBoostTable.Initialize({0.16f, 0.18f, 0.20f, 0.22f, 0.24f}, *level);
    DayOneOfMyNewLife_ElementResTable.Initialize({0.08f, 0.09f, 0.10f, 0.11f, 0.12f}, *level);
}
