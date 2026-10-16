#pragma once

#include "..\..\LightCone.h"

#include "../../../common/tables/lightConeStatusTables/harmony/dreamvilleAdventureTables/DreamvilleAdventureTables.h"
class DreamvilleAdventure : public LightCone {
public:
    DreamvilleAdventure(int rank);
    void onWarmerBasicAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId) override;
private:
    
    DreamvilleAdventureTables mTable;enum Effect {
        BASIC_DMG_UP,
        SKILL_DMG_UP,
        ULT_DMG_UP,
        MAX_EFFECTS
    };
    void grantMatchingAbilityBoost(BattleContext& ctx, BuffId buffId, BuffType buffType, Effect effect);
    bool isActivated = false;
    Effect currentEffect = MAX_EFFECTS;
};