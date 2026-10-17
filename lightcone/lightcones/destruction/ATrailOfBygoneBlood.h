#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/destruction/aTrailOfBygoneBloodTables/ATrailOfBygoneBloodTables.h"
class ATrailOfBygoneBlood : public Lightcone {
public:
    ATrailOfBygoneBlood(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:

    ATrailOfBygoneBloodTables mTable;
};