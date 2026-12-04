#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/preservation/journeyForeverPeacefulTables/JourneyForeverPeacefulTables.h"
//@class : JourneyForeverPeaceful :
//
//@class : detail
// @@
//
//@class public
// @func : ul

class JourneyForeverPeaceful : public Lightcone {
public:
    JourneyForeverPeacef//@class : JourneyForeverPeaceful :
//
//@class : detail
// @@
//
//@class public

ul(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    JourneyForeverPeacefulTables mTable;bool isActivated = false;
};