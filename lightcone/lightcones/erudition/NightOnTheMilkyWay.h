#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/nightOnTheMilkyWayTables/NightOnTheMilkyWayTables.h"
//@class : NightOnTheMilkyWay :
//
//@class : detail
// @@
//
//@class public

class NightOnTheMilkyWay : public Lightcone {
public:
    NightOnTheMilkyWay(int rank);
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerBreakEff(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void DebugPrintBefore(BattleContext& ctx) override;
    void DebugPrintAfter(BattleContext& ctx) override;
private:


    NightOnTheMilkyWayTables mTable;
};
