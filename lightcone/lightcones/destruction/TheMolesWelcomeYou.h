#pragma once

#include "..\..\LightCone.h"

class TheMolesWelcomeYou : public LightCone {
public:
    TheMolesWelcomeYou(int rank);
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getAtkBoost() const;
    void addAttackBoost(BattleContext& ctx, bool& activated);
    bool basicActivated = false;
    bool skillActivated = false;
    bool ultimateActivated = false;
};