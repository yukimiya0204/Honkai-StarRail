#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : BeforeTheTutorialMissionStartsTables :
//
//@class : detail
// @@
//
//@class public
// @func : getEffectHitRateTables
// @func : Get
// @func : getEpTables

class BeforeTheTutorialMissionStartsTables : public lightconeTable {
public:
    BeforeTheTutorialMissionStartsTables();
    ~BeforeTheTutorialMissionStartsTables();

    void Inititalize(int* level) override;
    float getEffectHitRateTables() const { return beforeTheTutorialMissionStarts_EffectHitRateTable.Get(); }
    float getEpTables() const { return beforeTheTutorialMissionStarts_EpTable.Get(); }

private:
    LightconeTable beforeTheTutorialMissionStarts_EffectHitRateTable;
    LightconeTable beforeTheTutorialMissionStarts_EpTable;
};
