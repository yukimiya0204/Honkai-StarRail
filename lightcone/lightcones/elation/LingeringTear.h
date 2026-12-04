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
    void onEquip(CharacterID characterId) override;
private:
    

    LingeringTearTables mTable;
};
