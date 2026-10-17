#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/destruction/aTrailOfBygoneBloodTables/ATrailOfBygoneBloodTables.h"
class ATrailOfBygoneBlood : public lightcone {
public:
    ATrailOfBygoneBlood(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:

    ATrailOfBygoneBloodTables mTable;
};