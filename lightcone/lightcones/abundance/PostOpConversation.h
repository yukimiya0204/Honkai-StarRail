#pragma once

#include "..\..\LightCone.h"

class PostOpConversation : public LightCone {
public:
    PostOpConversation(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    void onWarmerUltimateEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
    private:
    float getEnergyRegenRate() const;
    float getHealingBoost() const;
};