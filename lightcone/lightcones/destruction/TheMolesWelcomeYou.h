#pragma once

#include "..\..\Lightcone.h"
#include "../../../common/parameters/lightconeParameters/destruction/theMolesWelcomeYouTables/TheMolesWelcomeYouTables.h"
//@class : TheMolesWelcomeYou :
//
//@class : detail
// @@
//
//@class public
// @func : addAttackBoost

class TheMolesWelcomeYou : public Lightcone {
public:
    TheMolesWelcomeYou(int rank);
void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    TheMolesWelcomeYouTables mTable;void addAttackBoost(BattleContext& ctx, bool& activated);
    bool basicActivated = false;
    bool skillActivated = false;
    bool ultimateActivated = false;
};