#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/todayIsAnotherPeacefulDayTables/TodayIsAnotherPeacefulDayTables.h"
//@class : TodayIsAnotherPeacefulDay :
//
//@class : detail
// @@
//
//@class public
// @func : erPeacefulDay

class TodayIsAnotherPeacefulDay : public Lightcone {
public:
    TodayIsAnoth//@class : TodayIsAnotherPeacefulDay :
//
//@class : detail
// @@
//
//@class public

erPeacefulDay(int rank);
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    TodayIsAnotherPeacefulDayTables mTable;
};