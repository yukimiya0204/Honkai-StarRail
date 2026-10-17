#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/nihility/beforeTheTutorialMissionStartsTables/BeforeTheTutorialMissionStartsTables.h"
class BeforeTheTutorialMissionStarts : public LightCone {
public:
    BeforeTheTutorialMissionStarts(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    BeforeTheTutorialMissionStartsTables mTable;
};