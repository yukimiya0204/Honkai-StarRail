#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/erudition/todayIsAnotherPeacefulDayTables/TodayIsAnotherPeacefulDayTables.h"
class TodayIsAnotherPeacefulDay : public LightCone {
public:
    TodayIsAnotherPeacefulDay(int rank);
    void onBattleStart(BattleContext& ctx) override;
private:

    TodayIsAnotherPeacefulDayTables mTable;
};