#include "TheDayTheCosmosFellTables.h"

TheDayTheCosmosFellTables::TheDayTheCosmosFellTables() = default;
TheDayTheCosmosFellTables::~TheDayTheCosmosFellTables() = default;

void TheDayTheCosmosFellTables::Inititalize(int* level)
{
    theDayTheCosmosFell_AtkBoostTable.Initialize({0.16f, 0.18f, 0.20f, 0.22f, 0.24f}, *level);
    theDayTheCosmosFell_CritDmgBoostTable.Initialize({0.20f, 0.25f, 0.30f, 0.35f, 0.40f}, *level);
}
