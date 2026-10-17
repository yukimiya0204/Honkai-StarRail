#pragma once

#include "..\..\Lightcone.h"
#include "../../../common/parameters/lightconeParameters/hunt/subscribeForMoreTables/SubscribeForMoreTables.h"

class SubscribeForMore : public Lightcone {
public:
    SubscribeForMore(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    SubscribeForMoreTables mTable;bool isActivated = false;
};