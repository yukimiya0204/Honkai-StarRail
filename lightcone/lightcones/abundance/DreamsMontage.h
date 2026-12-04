#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/dreamsMontageTables/DreamsMontageTables.h"
//@class : DreamsMontage :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class DreamsMontage : public Lightcone {
public:
    DreamsMontage(int rank);
    void onEquip(Battl//@class : DreamsMontage :
//
//@class : detail
// @@
//
//@class public

eContext& ctx, CharacterID characterId) override;
    void onMyTurnStart(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:    

    DreamsMontageTables mTable;
};