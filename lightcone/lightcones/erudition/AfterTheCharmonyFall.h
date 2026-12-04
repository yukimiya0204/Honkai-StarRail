#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/afterTheCharmonyFallTables/AfterTheCharmonyFallTables.h"
//@class : AfterTheCharmonyFall :
//
//@class : detail
// @@
//
//@class public

class AfterTheCharmonyFall : public Lightcone {
public:
    AfterTheCharmonyFall(int rank);
    void onEquip(CharacterID characterId) override;
    void onWarmerUltimateEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    AfterTheCharmonyFallTables mTable;
};