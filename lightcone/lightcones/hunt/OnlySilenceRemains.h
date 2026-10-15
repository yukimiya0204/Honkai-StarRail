#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/hunt/onlySilenceRemainsTables/OnlySilenceRemainsTables.h"
class OnlySilenceRemains : public LightCone {
public:
    OnlySilenceRemains(int rank);
    void onEquip(BattleContext& ctx) override;
    void onBattleStart(BattleContext& ctx) override;
    void onTurnStart(BattleContext& ctx) override;
private:
    
    OnlySilenceRemainsTables mTable;void applyCritRateBuff(BattleContext& ctx);
    void checkCritRateBuff(BattleContext& ctx);
    bool isActivated = false;
};