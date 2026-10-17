#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/erudition/todayIsAnotherPeacefulDayTables/TodayIsAnotherPeacefulDayTables.h"
class TodayIsAnotherPeacefulDay : public lightcone {
public:
    TodayIsAnotherPeacefulDay(int rank);
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    TodayIsAnotherPeacefulDayTables mTable;
};