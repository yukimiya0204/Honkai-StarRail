#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/abundance/warmthShortensColdNightsTables/WarmthShortensColdNightsTables.h"
//@class : WarmthShortensColdNights :
//
//@class : detail
// @@
//
//@class public
// @func : dNights
// @func : healMember

class WarmthShortensColdNights : public Lightcone {
public:
    WarmthShortensCol//@class : WarmthShortensColdNights :
//
//@class : detail
// @@
//
//@class public

dNights(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    WarmthShortensColdNightsTables mTable;void  healMember(BattleContext& ctx);
};