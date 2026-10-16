#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/harmony/poisedToBloomTables/PoisedToBloomTables.h"
class PoisedToBloom : public LightCone {
public:
    PoisedToBloom(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;    
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    PoisedToBloomTables mTable;
};