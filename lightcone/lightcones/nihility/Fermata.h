#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/nihility/fermataTables/FermataTables.h"
//@class : Fermata :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip
// @func : checkBuff
// @func : checkBuffEnd

class Fermata : public Lightcone {
public:
    Fermata(int rank);
    void onEquip(BattleContext& ctx, CharacterID //@class : Fermata :
//
//@class : detail
// @@
//
//@class public

characterId) override;
    void onInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onDoT(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
    void onDoTEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    
    FermataTables mTable;void checkBuff(BattleContext& ctx, Enemy* enemy);
    void checkBuffEnd(BattleContext& ctx, Enemy* enemy);
    BuffEntry buff;
    bool isActivated = false;
};