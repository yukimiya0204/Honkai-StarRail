#pragma once

#include "..\..\Lightcone.h"
#include "../../../battle/calcs/Calc.h"
#include "../../../common/parameters/lightconeParameters/nihility/resolutionShinesAsPearlsOfSweatTables/ResolutionShinesAsPearlsOfSweatTables.h"

class ResolutionShinesAsPearlsO//@class : ResolutionShinesAsPearlsOfSweat :
//
//@class : detail
// @@
//
//@class public

fSweat : public Lightcone {
public:
    ResolutionShinesAsPearlsOfSweat(int rank);
    void onWarmerInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    Calc mDamageCalc;
    ResolutionShinesAsPearlsOfSweatTables mTable;
};