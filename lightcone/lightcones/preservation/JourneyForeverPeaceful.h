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
    JourneyForeverPeaceful(int rank);
    void onEquip(CharacterID characterId) override;
    void onTurnStart(CharacterID characterId) override;
private:
    
    JourneyForeverPeacefulTables mTable;bool isActivated = false;
};