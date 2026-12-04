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
    void onEquip(CharacterID characterId) override;
    void onBattleStart(CharacterID characterId) override;
    void onTurnStart(CharacterID characterId) override;
private:
    
    OnlySilenceRemainsTables mTable;void applyCritRateBuff();
    void checkCritRateBuff();
    bool isActivated = false;
};