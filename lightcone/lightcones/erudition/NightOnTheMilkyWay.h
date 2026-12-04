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
    void onTurnStart(CharacterID characterId) override;
    void onWarmerBreakEff(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void DebugPrintBefore() override;
    void DebugPrintAfter() override;
private:


    NightOnTheMilkyWayTables mTable;
};
