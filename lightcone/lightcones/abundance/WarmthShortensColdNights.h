#pragma once

#include "../../LightCone.h"

class WarmthShortensColdNights : public LightCone {
public:
    WarmthShortensColdNights(int rank);
    void onEquip(Character* character) override;
    void onBasicAttack(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onSkill(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getHpRate() const;
    float getHealRate() const;
    void  healMember(Character* character, BattleContext& ctx);
};