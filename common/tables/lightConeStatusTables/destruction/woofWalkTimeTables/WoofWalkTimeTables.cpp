#include "WoofWalkTimeTables.h"

WoofWalkTimeTables::WoofWalkTimeTables() = default;
WoofWalkTimeTables::~WoofWalkTimeTables() = default;

void WoofWalkTimeTables::Inititalize(int* level)
{
    WoofWalkTime_AtkBoostTable.Initialize({0.10f, 0.125f, 0.15f, 0.175f, 0.20f}, *level);
    WoofWalkTime_DmgBoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
}
