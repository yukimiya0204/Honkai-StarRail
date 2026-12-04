#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/destruction/flamesAfarTables/FlamesAfarTables.h"
//@class : FlamesAfar :
//
//@class : detail
// @@
//
//@class public
// @func : onWarmerHit

class FlamesAfar : public Lightcone {
public:
    FlamesAfar(int rank);
    void onWarmerHit(BattleContext//@class : FlamesAfar :
//
//@class : detail
// @@
//
//@class public

& ctx, Enemy* enemy, CharacterID characterId) override;
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onMyTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    FlamesAfarTables mTable;bool available;
};