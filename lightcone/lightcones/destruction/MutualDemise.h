#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/destruction/mutualDemiseTables/MutualDemiseTables.h"
class MutualDemise : public LightCone {
public:
    MutualDemise(int rank);
    
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;

private:
    
    MutualDemiseTables mTable;bool critRateActive;
};
