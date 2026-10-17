#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/preservation/defenseTables/DefenseTables.h"
class Defense : public lightcone {
public:
    Defense(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    DefenseTables mTable;
};
