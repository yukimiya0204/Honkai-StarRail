#pragma once

#include "..\..\Lightcone.h"

#include "../../../common/parameters/lightconeParameters/harmony/dreamvilleAdventureTables/DreamvilleAdventureTables.h"
//@class : DreamvilleAdventure :
//
//@class : detail
// @@
//
//@class public
// @func : grantMatchingAbilityBoost

class DreamvilleAdventure : public Lightcone {
public:
    DreamvilleAdventure(int rank);
  void onWarmerBasicAttack(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerSkill(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerUltimate(std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    DreamvilleAdventureTables mTable;enum Effect {
        BASIC_DMG_UP,
        SKILL_DMG_UP,
        ULT_DMG_UP,
        MAX_EFFECTS
    };
    void grantMatchingAbilityBoost(BuffId buffId, BuffType buffType, Effect effect);
    bool isActivated = false;
    Effect currentEffect = MAX_EFFECTS;
};