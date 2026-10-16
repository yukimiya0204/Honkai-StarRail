#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/hunt/subscribeForMoreTables/SubscribeForMoreTables.h"
class SubscribeForMore : public LightCone {
public:
    SubscribeForMore(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    SubscribeForMoreTables mTable;bool isActivated = false;
};