#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/abundance/cornucopiaTables/CornucopiaTables.h"
//@class : Cornucopia :
//
//@class : detail
// @@
//
//@class public
// @func : applyHealingBoostBuff
// @func : removeHealingBoostBuff

class Cornucopia : public Lightcone {
public:
    Cornucopia(int rank);

    // スキル・奥義使用時に治療量をブースト
    voi//@class : Cornucopia :
//
//@class : detail
// @@
//
//@class public

d onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)       override;
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)    override;
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)    override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)    override;
private:

    
    CornucopiaTables mTable;void applyHealingBoostBuff(BattleContext& ctx);
    void removeHealingBoostBuff(BattleContext& ctx);
};
