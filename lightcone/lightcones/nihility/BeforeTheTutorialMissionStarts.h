#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/nihility/beforeTheTutorialMissionStartsTables/BeforeTheTutorialMissionStartsTables.h"
//@class : BeforeTheTutorialMissionStarts :
//
//@class : detail
// @@
//
//@class public

class BeforeTheTutorialMissionStarts : public Lightcone {
public:
  BeforeTheTutorialMissionStarts(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    BeforeTheTutorialMissionStartsTables mTable;
};