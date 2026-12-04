#pragma once

#include "..\..\Lightcone.h"
#include "../../../common/parameters/lightconeParameters/nihility/weWillMeetAgainTables/WeWillMeetAgainTables.h"
//@class : WeWillMeetAgain :
//
//@class : detail
// @@
//
//@class public
// @func : onEquip
// @func : applyAdditionalDmg

class WeWillMeetAgain : public Lightcone {
public:
    WeWillMeetAgain(int rank);
    void onEquip(Ba//@class : WeWillMeetAgain :
//
//@class : detail
// @@
//
//@class public

ttleContext& ctx, CharacterID characterId) override;
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select, CharacterID characterId) override;
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select, CharacterID characterId) override;
private:
    
    WeWillMeetAgainTables mTable;
    void applyAdditionalDmg(Character* character, BattleContext& ctx, std::vector<Enemy*>& enemies);
};