#include "TheSeriousnessOfBreakfastTables.h"

TheSeriousnessOfBreakfastTables::TheSeriousnessOfBreakfastTables() = default;
TheSeriousnessOfBreakfastTables::~TheSeriousnessOfBreakfastTables() = default;

void TheSeriousnessOfBreakfastTables::Inititalize(int* level)
{
    TheSeriousnessOfBreakfast_DmgBoostTable.Initialize({0.12f, 0.15f, 0.18f, 0.21f, 0.24f}, *level);
    TheSeriousnessOfBreakfast_AtkBoostTable.Initialize({0.04f, 0.05f, 0.06f, 0.07f, 0.08f}, *level);
}
