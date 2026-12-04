#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/abundance/perfectTimingTables/PerfectTimingTables.h"
//@class : PerfectTiming :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip
// @func : calcHealingBoost

class PerfectTiming : public Lightcone {
public:
    PerfectTiming(int rank);
    void onEquip(BattleC//@class : PerfectTiming :
//
//@class : detail
// @@
//
//@class public

ontext& ctx, CharacterID characterId) override;
private:

    
    PerfectTimingTables mTable;float calcHealingBoost(BattleContext& ctx) const;
};