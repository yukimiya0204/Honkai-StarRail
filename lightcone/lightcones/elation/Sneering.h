#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/elation/sneeringTables/SneeringTables.h"
class Sneering : public Lightcone {
public:
    Sneering(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:
    SneeringTables mTable;
};
