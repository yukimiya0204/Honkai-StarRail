#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/abundance/cornucopiaTables/CornucopiaTables.h"
class Cornucopia : public LightCone {
public:
    Cornucopia(int rank);

    // スキル・奥義使用時に治療量をブースト
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)       override;
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)    override;
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)    override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)    override;
private:

    
    CornucopiaTables mTable;void applyHealingBoostBuff(BattleContext& ctx);
    void removeHealingBoostBuff(BattleContext& ctx);
};
