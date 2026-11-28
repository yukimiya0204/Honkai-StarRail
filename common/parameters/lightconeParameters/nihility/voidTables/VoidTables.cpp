#include "VoidTables.h"

VoidTables::VoidTables() = default;
VoidTables::~VoidTables() = default;

void VoidTables::Inititalize(int* level)
{
    void_EffectHitRateTable.Initialize({0.20f, 0.25f, 0.30f, 0.35f, 0.40f}, *level);
}
