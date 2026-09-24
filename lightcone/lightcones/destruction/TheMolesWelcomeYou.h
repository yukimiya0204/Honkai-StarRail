#pragma once

#include "../../LightCone.h"

class TheMolesWelcomeYou : public LightCone {
public:
    TheMolesWelcomeYou(int rank);
    void onBasicAttackEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onSkillEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onUltimateEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getAtkBoost() const;
    void addAttackBoost(Character* character, bool& activated);
    bool basicActivated = false;
    bool skillActivated = false;
    bool ultimateActivated = false;
};