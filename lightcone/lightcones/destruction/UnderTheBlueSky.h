#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/destruction/underTheBlueSkyTables/UnderTheBlueSkyTables.h"
//@class : UnderTheBlueSky :
//
//@class : detail
// @@
//
//@class public

class UnderTheBlueSky : public Lightcone {
public:
    UnderTheBlueSky(int rank);
    void onEquip(CharacterID characterId) override;
    void onWarmerKill(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    UnderTheBlueSkyTables mTable;
};