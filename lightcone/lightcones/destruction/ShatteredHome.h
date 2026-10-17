#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/destruction/shatteredHomeTables/ShatteredHomeTables.h"
class ShatteredHome : public Lightcone {
public:
    ShatteredHome(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    ShatteredHomeTables mTable;BuffEntry buff;
};
