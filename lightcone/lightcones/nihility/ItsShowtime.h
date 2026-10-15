#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/nihility/itsShowtimeTables/ItsShowtimeTables.h"
class ItsShowtime : public LightCone {
public:
    ItsShowtime(int rank);
    void onBattleStart(BattleContext& ctx) override;
    void onTurnStart(BattleContext& ctx) override;
    void onDebuffApplied(BattleContext& ctx, Enemy* enemy) override;
private:
    
    ItsShowtimeTables mTable;const int maxStack = 3;
    const float threshold = 0.80f;
};