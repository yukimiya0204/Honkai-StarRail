#pragma once

#include "..\..\LightCone.h"

class DreamvilleAdventure : public LightCone {
public:
    DreamvilleAdventure(int rank);
    void onWarmerBasicAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    enum Effect {
        BASIC_DMG_UP,
        SKILL_DMG_UP,
        ULT_DMG_UP,
        MAX_EFFECTS
    };
    float getDmgBoost() const;
    void grantMatchingAbilityBoost(BattleContext& ctx, BuffId buffId, BuffType buffType, Effect effect);
    bool isActivated = false;
    Effect currentEffect = MAX_EFFECTS;
};