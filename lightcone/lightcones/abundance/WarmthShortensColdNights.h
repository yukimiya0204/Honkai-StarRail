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
    WarmthShortensColdNights(int rank);
    void onEquip(CharacterID characterId) override;
    void onWarmerBasicAttackEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerSkillEnd(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    WarmthShortensColdNightsTables mTable;void  healMember();
};