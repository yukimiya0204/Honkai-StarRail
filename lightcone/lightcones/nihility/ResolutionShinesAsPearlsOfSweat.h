#pragma once

#include "..\..\Lightcone.h"
#include "../../../battle/damage/DamageCalc.h"
#include "../../../common/parameters/lightconeParameters/nihility/resolutionShinesAsPearlsOfSweatTables/ResolutionShinesAsPearlsOfSweatTables.h"
class ResolutionShinesAsPearlsOfSweat : public Lightcone {
public:
    ResolutionShinesAsPearlsOfSweat(int rank);
    void onWarmerInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    DamageCalc mDamageCalc;
    ResolutionShinesAsPearlsOfSweatTables mTable;
};