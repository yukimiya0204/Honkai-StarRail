#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class BeforeTheTutorialMissionStartsTables : public lightconeTable {
public:
    BeforeTheTutorialMissionStartsTables();
    ~BeforeTheTutorialMissionStartsTables();

    void Inititalize(int* level) override;
    float getEffectHitRateTables() const { return BeforeTheTutorialMissionStarts_EffectHitRateTable.Get(); }
    float getEpTables() const { return BeforeTheTutorialMissionStarts_EpTable.Get(); }

private:
    LightconeTable BeforeTheTutorialMissionStarts_EffectHitRateTable;
    LightconeTable BeforeTheTutorialMissionStarts_EpTable;
};
