#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/preservation/pioneeringTables/PioneeringTables.h"
class Pioneering : public lightcone {
public:
    Pioneering(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerBreakEff(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    PioneeringTables mTable;
};
