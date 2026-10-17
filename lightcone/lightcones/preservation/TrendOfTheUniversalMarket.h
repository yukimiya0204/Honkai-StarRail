#pragma once

#include "..\..\Lightcone.h"
#include "../../../battle/damage/DamageCalc.h"

#include "../../../common/parameters/lightconeParameters/preservation/trendOfTheUniversalMarketTables/TrendOfTheUniversalMarketTables.h"
class TrendOfTheUniversalMarket : public lightcone {
public:
    TrendOfTheUniversalMarket(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    DamageCalc mDamageCalc;
    TrendOfTheUniversalMarketTables mTable;
};