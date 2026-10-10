#pragma once

#include "..\..\LightCone.h"

class WarmthShortensColdNights : public LightCone {
public:
    WarmthShortensColdNights(int rank);
    void onEquip(BattleContext& ctx) override;
    void onBasicAttack(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onSkill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getHpRate() const;
    float getHealRate() const;
    void  healMember(BattleContext& ctx);
};