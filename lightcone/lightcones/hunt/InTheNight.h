// include/lightcone/lightcones/InTheNight.h
#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/hunt/inTheNightTables/InTheNightTables.h"
class InTheNight : public LightCone {
public:
    InTheNight(int rank);
   

    // スキル・奥義使用時にATKブーストを付与
    void onEquip(BattleContext& ctx, CharacterID characterId)    override;
    void onBasicAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;

private:



    InTheNightTables mTable;
};