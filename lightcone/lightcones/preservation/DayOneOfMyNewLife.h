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
 void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    DayOneOfMyNewLifeTables mTable;
};