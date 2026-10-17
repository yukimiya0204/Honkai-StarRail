#pragma once

#include "..\..\Lightcone.h"

lightcone
#include "../../../common/parameters/llightconearameters/preservation/journeyForeverPeacefulTables/JourneyForeverPeacefulTables.h"
class JourneyForeverPeaceful : public LightCone {
public:
    JourneyForeverPeaceful(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    
    JourneyForeverPeacefulTables mTable;bool isActivated = false;
};