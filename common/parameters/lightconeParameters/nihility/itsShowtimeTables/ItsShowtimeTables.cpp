#include "ItsShowtimeTables.h"

ItsShowtimeTables::ItsShowtimeTables() = default;
ItsShowtimeTables::~ItsShowtimeTables() = default;

void ItsShowtimeTables::Inititalize(int* level)
{
    ItsShowtime_AtkBoostTable.Initialize({0.20f, 0.24f, 0.28f, 0.32f, 0.36f}, *level);
    ItsShowtime_DmgBoostTable.Initialize({0.06f, 0.07f, 0.08f, 0.09f, 0.10f}, *level);
}
