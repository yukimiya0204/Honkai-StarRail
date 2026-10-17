#pragma once

#include "..\..\Lightcone.h"

lightcone
#include "../../../commonlightconers/lightconeParameters/hunt/swordplayTables/SwordplayTables.h"
class Swordplay : public LightCone {
public:
    Swordplay(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select, CharacterID characterId) override;
private:
    
    SwordplayTables mTable;std::vector<Enemy*> affectedEnemies;
    bool isActivated = false;
};