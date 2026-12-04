#pragma once

#include "..\..\Lightcone.h"
#include "../../../common/parameters/lightconeParameters/hunt/subscribeForMoreTables/SubscribeForMoreTables.h"
//@class : SubscribeForMore :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class SubscribeForMore : public Lightcone {
public:
    SubscribeForMore(int rank);
    void onEquip(Ba//@class : SubscribeForMore :
//
//@class : detail
// @@
//
//@class public

ttleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    SubscribeForMoreTables mTable;bool isActivated = false;
};