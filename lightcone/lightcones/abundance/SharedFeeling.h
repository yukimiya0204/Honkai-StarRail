#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/sharedFeelingTables/SharedFeelingTables.h"
//@class : SharedFeeling :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class SharedFeeling : public Lightcone {
public:
    SharedFeeling(int rank);
    void onEquip(CharacterID characterId) override;
    void onWarmerSkill(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    SharedFeelingTables mTable;
};