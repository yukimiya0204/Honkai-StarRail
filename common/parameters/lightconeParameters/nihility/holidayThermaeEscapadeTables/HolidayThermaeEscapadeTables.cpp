#include "HolidayThermaeEscapadeTables.h"

HolidayThermaeEscapadeTables::HolidayThermaeEscapadeTables() = default;
HolidayThermaeEscapadeTables::~HolidayThermaeEscapadeTables() = default;

void HolidayThermaeEscapadeTables::Inititalize(int* level)
{
    holidayThermaeEscapade_DmgBoostTable.Initialize({0.16f, 0.20f, 0.24f, 0.28f, 0.32f}, *level);
    holidayThermaeEscapade_DmgTakenBoostTable.Initialize({0.10f, 0.115f, 0.13f, 0.145f, 0.16f}, *level);
}
