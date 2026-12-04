#pragma once

#include "..\..\Lightcone.h"
#include "../../../common/parameters/lightconeParameters/hunt/onlySilenceRemainsTables/OnlySilenceRemainsTables.h"
//@class : OnlySilenceRemains :
//
//@class : detail
// @@
//
//@class public
// @func : applyCritRateBuff
// @func : checkCritRateBuff

class OnlySilenceRemains : public Lightcone {
public:
    OnlySilenceRemains(int rank);
    void on//@class : OnlySilenceRemains :
//
//@class : detail
// @@
//
//@class public

Equip(BattleContext& ctx, CharacterID characterId) override;
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    OnlySilenceRemainsTables mTable;void applyCritRateBuff(BattleContext& ctx);
    void checkCritRateBuff(BattleContext& ctx);
    bool isActivated = false;
};