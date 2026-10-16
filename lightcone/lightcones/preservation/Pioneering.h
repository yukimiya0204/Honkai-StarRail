#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/preservation/pioneeringTables/PioneeringTables.h"
class Pioneering : public LightCone {
public:
    Pioneering(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerBreakEff(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    PioneeringTables mTable;
};
