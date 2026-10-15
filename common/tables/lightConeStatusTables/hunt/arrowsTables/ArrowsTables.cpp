#include "ArrowsTables.h"

ArrowsTables::ArrowsTables() = default;
ArrowsTables::~ArrowsTables() = default;

void ArrowsTables::Inititalize(int* level)
{
    Arrows_CritRateTable.Initialize({0.06f, 0.07f, 0.08f, 0.09f, 0.10f}, *level);
}
