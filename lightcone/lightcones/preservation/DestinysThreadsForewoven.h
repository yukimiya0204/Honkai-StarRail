#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/preservation/destinysThreadsForewovenTables/DestinysThreadsForewovenTables.h"
//@class : DestinysThreadsForewoven :
//
//@class : detail
// @@
//
//@class public
// @func : adsForewoven

class DestinysThreadsForewoven : public Lightcone {
public:
    DestinysThre//@class : DestinysThreadsForewoven :
//
//@class : detail
// @@
//
//@class public

adsForewoven(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:

    DestinysThreadsForewovenTables mTable;
};