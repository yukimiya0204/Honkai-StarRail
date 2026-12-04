#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/harmony/theForeverVictualTables/TheForeverVictualTables.h"
//@class : TheForeverVictual :
//
//@class : detail
// @@
//
//@class public

class TheForeverVictual : public Lightcone {
public:
    TheForeverVictual(int rank);
    void onEquip(CharacterID characterId) override;
    void onWarmerSkillEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    TheForeverVictualTables mTable;
};