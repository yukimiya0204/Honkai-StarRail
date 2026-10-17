#pragma once

#include "../../../LightconeTable.h"

class BeforeTheTutorialMissionStartsTables : public lightconeTable {
public:
    BeforeTheTutorialMissionStartsTables();
    ~BeforeTheTutorialMissionStartsTables();

    void Inititalize(int* level) override;
    float getEffectHitRateTables() const { return BeforeTheTutorialMissionStarts_EffectHitRateTable.Get(); }
    float getEpTables() const { return BeforeTheTutorialMissionStarts_EpTable.Get(); }

private:
    TrajectoryTable BeforeTheTutorialMissionStarts_EffectHitRateTable;
    TrajectoryTable BeforeTheTutorialMissionStarts_EpTable;
};
