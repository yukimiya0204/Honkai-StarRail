#pragma once

#include "../../LightCone.h"

class ThisIsMe : public LightCone {
public:
    ThisIsMe(int rank);
    void onEquip(Character* character) override;
    void onUltimateEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& enemies) override;
    float getAdditiveValue(Character* character, Unit_ID enemy_id);

private:
    float getDefBoost() const;
    float getMagnification() const;
    std::vector<Unit_ID> activatedEnemies;
};