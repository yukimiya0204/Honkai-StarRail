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
    void onWarmerSkill(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)       override;
    void onWarmerSkillEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)    override;
    void onWarmerUltimate(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)    override;
    void onWarmerUltimateEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)    override;
private:

    
    CornucopiaTables mTable;void applyHealingBoostBuff();
    void removeHealingBoostBuff();
};
