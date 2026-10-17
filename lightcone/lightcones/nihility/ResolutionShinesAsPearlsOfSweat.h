#pragma once

#include "..\..\LightCone.h"
#include "../../../battle/damage/DamageCalc.h"
#include "../../../common/tables/lightConeStatusTables/nihility/resolutionShinesAsPearlsOfSweatTables/ResolutionShinesAsPearlsOfSweatTables.h"
class ResolutionShinesAsPearlsOfSweat : public LightCone {
public:
    ResolutionShinesAsPearlsOfSweat(int rank);
    void onWarmerInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    DamageCalc mDamageCalc;
    ResolutionShinesAsPearlsOfSweatTables mTable;
};