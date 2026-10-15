#include "InPursuitOfTheWindTables.h"

InPursuitOfTheWindTables::InPursuitOfTheWindTables() = default;
InPursuitOfTheWindTables::~InPursuitOfTheWindTables() = default;

void InPursuitOfTheWindTables::Inititalize(int* level)
{
    InPursuitOfTheWind_BreakEffectBoostTable.Initialize({0.16f, 0.18f, 0.20f, 0.22f, 0.24f}, *level);
}
