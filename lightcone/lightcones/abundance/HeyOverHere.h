#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/heyOverHereTables/HeyOverHereTables.h"
class HeyOverHere : public lightcone {
public:
    HeyOverHere(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:

    HeyOverHereTables mTable;
};