#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/abundance/perfectTimingTables/PerfectTimingTables.h"
class PerfectTiming : public Lightcone {
public:
    PerfectTiming(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:

    
    PerfectTimingTables mTable;float calcHealingBoost(BattleContext& ctx) const;
};