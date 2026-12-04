#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/heyOverHereTables/HeyOverHereTables.h"
//@class : HeyOverHere :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class HeyOverHere : public Lightcone {
public:
    HeyOverHere(int rank);
    void onEquip(CharacterID characterId) override;
    void onWarmerSkill(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    HeyOverHereTables mTable;
};