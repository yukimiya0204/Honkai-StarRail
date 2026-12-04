#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/theSeriousnessOfBreakfastTables/TheSeriousnessOfBreakfastTables.h"
//@class : TheSeriousnessOfBreakfast :
//
//@class : detail
// @@
//
//@class public
// @func : ssOfBreakfast

class TheSeriousnessOfBreakfast : public Lightcone {
public:
    TheSeriousnessOfBreakfast(int rank);
    void onEquip(CharacterID characterId) override;
    void onWarmerKill(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    TheSeriousnessOfBreakfastTables mTable;
};