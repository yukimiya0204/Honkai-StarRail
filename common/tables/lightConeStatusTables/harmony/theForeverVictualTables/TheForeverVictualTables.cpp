#include "TheForeverVictualTables.h"

TheForeverVictualTables::TheForeverVictualTables() = default;
TheForeverVictualTables::~TheForeverVictualTables() = default;

void TheForeverVictualTables::Inititalize(int* level)
{
    TheForeverVictual_Atk1BoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
    TheForeverVictual_Atk2BoostTable.Initialize({0.08f, 0.10f, 0.12f, 0.14f, 0.16f}, *level);
}
