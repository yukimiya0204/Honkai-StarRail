#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/elation/sneeringTables/SneeringTables.h"
class Sneering : public lightcone {
public:
    Sneering(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:
    SneeringTables mTable;
};
