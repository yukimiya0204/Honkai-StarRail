#pragma once

#include "../../LightCone.h"

class TheBirthOfTheSelf : public LightCone {
public:
    TheBirthOfTheSelf(int rank);
    void onEquip(Character* character) override;
    void onInspectEnemy(Character* character, BattleContext& ctx, Enemy* enemy) override;
    void onInspectEnemyEnd(Character* character, BattleContext& ctx, Enemy* enemy) override;
private:
    float getFollowDmgBoost() const;
    bool isActivated;
};