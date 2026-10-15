#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/nihility/beforeTheTutorialMissionStartsTables/BeforeTheTutorialMissionStartsTables.h"
class BeforeTheTutorialMissionStarts : public LightCone {
public:
    BeforeTheTutorialMissionStarts(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:

    BeforeTheTutorialMissionStartsTables mTable;
};