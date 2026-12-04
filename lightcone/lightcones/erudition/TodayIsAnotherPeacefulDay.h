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
    TodayIsAnotherPeacefulDay(int rank);
    void onBattleStart(CharacterID characterId) override;
private:

    TodayIsAnotherPeacefulDayTables mTable;
};