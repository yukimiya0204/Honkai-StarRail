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
    DestinysThreadsForewoven(int rank);
    void onEquip(CharacterID characterId) override;
    void onBattleStart(CharacterID characterId) override;
    void onTurnStart(CharacterID characterId) override;
private:

    DestinysThreadsForewovenTables mTable;
};