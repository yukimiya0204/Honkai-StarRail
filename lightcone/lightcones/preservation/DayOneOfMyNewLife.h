#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/preservation/dayOneOfMyNewLifeTables/DayOneOfMyNewLifeTables.h"
//@class : DayOneOfMyNewLife :
//
//@class : detail
// @@
//
//@class public

class DayOneOfMyNewLife : public Lightcone {
public:
    DayOneOfMyNewLife(int rank);
 void onEquip(CharacterID characterId) override;
    void onBattleStart(CharacterID characterId) override;
private:

    DayOneOfMyNewLifeTables mTable;
};