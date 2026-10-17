#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/harmony/poisedToBloomTables/PoisedToBloomTables.h"
class PoisedToBloom : public Lightcone {
public:
    PoisedToBloom(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;    
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    PoisedToBloomTables mTable;
};