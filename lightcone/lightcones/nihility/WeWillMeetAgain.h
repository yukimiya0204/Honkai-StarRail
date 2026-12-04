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
    void onEquip(CharacterID characterId) override;
    void onWarmerBasicAttackEnd(std::vector<Enemy*>& enemies, int select, CharacterID characterId) override;
    void onWarmerSkillEnd(std::vector<Enemy*>& enemies, int select, CharacterID characterId) override;
private:
    
    WeWillMeetAgainTables mTable;
    void applyAdditionalDmg(Character* character, std::vector<Enemy*>& enemies);
};