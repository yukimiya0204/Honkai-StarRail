#pragma once

#include "..\..\Lightcone.h"
#include "../../../battle/calcs/Calc.h"

#include "../../../common/parameters/lightconeParameters/preservation/trendOfTheUniversalMarketTables/TrendOfTheUniversalMarketTables.h"
class TrendOfTheUniversalMarket : public Lightcone {
public:
    TrendOfTheUniversalMarket(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    Calc mDamageCalc;
    TrendOfTheUniversalMarketTables mTable;
};