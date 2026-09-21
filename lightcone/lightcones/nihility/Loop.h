#pragma once

#include "../../LightCone.h"

class Loop : public LightCone {
public:
    Loop(int rank);
    void onEquip(Character* character) override;
    void onInspectEnemy(Character* character, BattleContext& ctx, Enemy* target) override;
    void onInspectEnemyEnd(Character* character, BattleContext& ctx, Enemy* target) override;
private:
    bool InspectBoosted;
    float getDamageBoost() const;
    BuffEntry buff;
};
