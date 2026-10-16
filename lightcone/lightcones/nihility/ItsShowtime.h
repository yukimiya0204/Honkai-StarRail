#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/nihility/itsShowtimeTables/ItsShowtimeTables.h"
class ItsShowtime : public LightCone {
public:
    ItsShowtime(int rank);
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
    void onDebuffApplied(BattleContext& ctx, Enemy* enemy, CharacterID characterId) override;
private:
    
    ItsShowtimeTables mTable;const int maxStack = 3;
    const float threshold = 0.80f;
};