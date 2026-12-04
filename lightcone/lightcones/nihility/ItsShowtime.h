#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/nihility/itsShowtimeTables/ItsShowtimeTables.h"
//@class : ItsShowtime :
//
//@class : detail
// @@
//
//@class public
// @func : onBattleStart

class ItsShowtime : public Lightcone {
public:
    ItsShowtime(int rank);
    void onBattleStart(BattleCont//@class : ItsShowtime :
//
//@class : detail
// @@
//
//@class public

ext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
    void onDebuffApplied(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    
    ItsShowtimeTables mTable;const int maxStack = 3;
    const float threshold = 0.80f;
};