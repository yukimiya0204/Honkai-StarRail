#pragma once

#include "../../LightCone.h"

class PostOpConversation : public LightCone {
public:
    PostOpConversation(int rank);
    void onEquip(Character* character) override;
    void onUltimate(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onUltimateEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    private:
    float getEnergyRegenRate() const;
    float getHealingBoost() const;
};