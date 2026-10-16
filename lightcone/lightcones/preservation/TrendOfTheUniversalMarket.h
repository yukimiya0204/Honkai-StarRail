#pragma once

#include "..\..\LightCone.h"
#include "../../../battle/damage/DamageCalc.h"

#include "../../../common/tables/lightConeStatusTables/preservation/trendOfTheUniversalMarketTables/TrendOfTheUniversalMarketTables.h"
class TrendOfTheUniversalMarket : public LightCone {
public:
    TrendOfTheUniversalMarket(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    DamageCalc mDamageCalc;
    TrendOfTheUniversalMarketTables mTable;
};