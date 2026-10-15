#include "ATrailOfBygoneBloodTables.h"

ATrailOfBygoneBloodTables::ATrailOfBygoneBloodTables() = default;
ATrailOfBygoneBloodTables::~ATrailOfBygoneBloodTables() = default;

void ATrailOfBygoneBloodTables::Inititalize(int* level)
{
    ATrailOfBygoneBlood_CritRateBoostTable.Initialize({0.12f, 0.14f, 0.16f, 0.18f, 0.20f}, *level);
    ATrailOfBygoneBlood_SkillAndUltDmgBoostTable.Initialize({0.24f, 0.28f, 0.32f, 0.36f, 0.40f}, *level);
}
