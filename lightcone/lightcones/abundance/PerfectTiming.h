#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/abundance/perfectTimingTables/PerfectTimingTables.h"
class PerfectTiming : public LightCone {
public:
    PerfectTiming(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:

    
    PerfectTimingTables mTable;float calcHealingBoost(BattleContext& ctx) const;
};