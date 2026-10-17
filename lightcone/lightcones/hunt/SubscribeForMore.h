#pragma once

#include "..\..\Lightcone.h"

lightcone
#include "../../../common/paramelightconetconeParameters/hunt/subscribeForMoreTables/SubscribeForMoreTables.h"
class SubscribeForMore : public LightCone {
public:
    SubscribeForMore(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    SubscribeForMoreTables mTable;bool isActivated = false;
};