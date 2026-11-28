#include "RaceToTheHorizonTables.h"

RaceToTheHorizonTables::RaceToTheHorizonTables() = default;
RaceToTheHorizonTables::~RaceToTheHorizonTables() = default;

void RaceToTheHorizonTables::Inititalize(int* level)
{
    raceToTheHorizon_AtkBoostTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
    raceToTheHorizon_CritDmgBoostTable.Initialize({0.03f, 0.035f, 0.04f, 0.045f, 0.05f}, *level);
}
