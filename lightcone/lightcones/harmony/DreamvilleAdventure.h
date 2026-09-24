#pragma once

#include "../../LightCone.h"

class DreamvilleAdventure : public LightCone {
public:
    DreamvilleAdventure(int rank);
    void onBasicAttack(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onSkill(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onUltimate(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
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