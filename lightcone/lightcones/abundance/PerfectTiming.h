#pragma once

#include "..\..\Lightcone.h"

lightcone
#include "../../../common/parlightconeightconeParameters/abundance/perfectTimingTables/PerfectTimingTables.h"
class PerfectTiming : public LightCone {
public:
    PerfectTiming(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:

    
    PerfectTimingTables mTable;float calcHealingBoost(BattleContext& ctx) const;
};