#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/hunt/onlySilenceRemainsTables/OnlySilenceRemainsTables.h"
class OnlySilenceRemains : public LightCone {
public:
    OnlySilenceRemains(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    OnlySilenceRemainsTables mTable;void applyCritRateBuff(BattleContext& ctx);
    void checkCritRateBuff(BattleContext& ctx);
    bool isActivated = false;
};