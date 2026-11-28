#include "ChorusTables.h"

ChorusTables::ChorusTables() = default;
ChorusTables::~ChorusTables() = default;

void ChorusTables::Inititalize(int* level)
{
    chorus_AttackBoostTable.Initialize({0.08f, 0.09f, 0.10f, 0.11f, 0.12f}, *level);
}
