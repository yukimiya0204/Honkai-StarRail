#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/geniusesReposeTables/GeniusesReposeTables.h"
//@class : GeniusesRepose :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip

class GeniusesRepose : public Lightcone {
public:
    GeniusesRepose(int rank);
    void onEquip(CharacterID characterId) override;
    void onWarmerKill(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    GeniusesReposeTables mTable;
};