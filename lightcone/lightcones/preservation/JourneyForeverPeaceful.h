#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/preservation/journeyForeverPeacefulTables/JourneyForeverPeacefulTables.h"
class JourneyForeverPeaceful : public LightCone {
public:
    JourneyForeverPeaceful(int rank);
    void onEquip(BattleContext& ctx) override;
    void onTurnStart(BattleContext& ctx) override;
private:
    
    JourneyForeverPeacefulTables mTable;bool isActivated = false;
};