#include "BeforeTheTutorialMissionStartsTables.h"

BeforeTheTutorialMissionStartsTables::BeforeTheTutorialMissionStartsTables() = default;
BeforeTheTutorialMissionStartsTables::~BeforeTheTutorialMissionStartsTables() = default;

void BeforeTheTutorialMissionStartsTables::Inititalize(int* level)
{
    BeforeTheTutorialMissionStarts_EffectHitRateTable.Initialize({0.20f, 0.25f, 0.30f, 0.35f, 0.40f}, *level);
    BeforeTheTutorialMissionStarts_EpTable.Initialize({4.0f, 5.0f, 6.0f, 7.0f, 8.0f}, *level);
}
