#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/elation/lingeringTearTables/LingeringTearTables.h"
//@class : LingeringTear :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class LingeringTear : public Lightcone {
public:
    LingeringTear(int rank);
    void onEquip(BattleC//@class : LingeringTear :
//
//@class : detail
// @@
//
//@class public

ontext& ctx, CharacterID characterId) override;
private:
    

    LingeringTearTables mTable;
};
