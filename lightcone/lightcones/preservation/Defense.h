#pragma once

#include "../../LightCone.h"

class Defense : public LightCone {
public:
    Defense(int rank);
    void onEquip(Character* character) override;
    void onUltimate(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getHpHealRate() const;
};
