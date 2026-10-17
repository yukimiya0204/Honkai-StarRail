#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/destruction/mutualDemiseTables/MutualDemiseTables.h"
class MutualDemise : public Lightcone {
public:
    MutualDemise(int rank);
    
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;

private:
    
    MutualDemiseTables mTable;bool critRateActive;
};
