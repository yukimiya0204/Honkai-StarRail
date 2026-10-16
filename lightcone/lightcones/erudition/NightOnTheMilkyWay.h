#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/erudition/nightOnTheMilkyWayTables/NightOnTheMilkyWayTables.h"
class NightOnTheMilkyWay : public LightCone {
public:
    NightOnTheMilkyWay(int rank);
   

    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerBreakEff(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void DebugPrintBefore(BattleContext& ctx, CharacterID characterId) override;
    void DebugPrintAfter(BattleContext& ctx, CharacterID characterId) override;
private:


    NightOnTheMilkyWayTables mTable;
};
