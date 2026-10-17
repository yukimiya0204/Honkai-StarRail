#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/preservation/journeyForeverPeacefulTables/JourneyForeverPeacefulTables.h"
class JourneyForeverPeaceful : public Lightcone {
public:
    JourneyForeverPeaceful(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    JourneyForeverPeacefulTables mTable;bool isActivated = false;
};