#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/harmony/poisedToBloomTables/PoisedToBloomTables.h"
class PoisedToBloom : public LightCone {
public:
    PoisedToBloom(int rank);
    void onEquip(BattleContext& ctx) override;    
    void onBattleStart(BattleContext& ctx) override;
private:

    PoisedToBloomTables mTable;
};