#include "EyesOfThePreyTables.h"

EyesOfThePreyTables::EyesOfThePreyTables() = default;
EyesOfThePreyTables::~EyesOfThePreyTables() = default;

void EyesOfThePreyTables::Inititalize(int* level)
{
    EyesOfThePrey_EffectHitBoostTable.Initialize({0.20f, 0.25f, 0.30f, 0.35f, 0.40f}, *level);
    EyesOfThePrey_DotDmgBoostTable.Initialize({0.24f, 0.30f, 0.36f, 0.42f, 0.48f}, *level);
}
