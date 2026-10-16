#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/elation/sneeringTables/SneeringTables.h"
class Sneering : public LightCone {
public:
    Sneering(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
private:
    SneeringTables mTable;
};
