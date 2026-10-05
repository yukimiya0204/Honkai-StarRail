#pragma once

#include "..\..\LightCone.h"

class BeforeTheTutorialMissionStarts : public LightCone {
public:
    BeforeTheTutorialMissionStarts(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getEffectHitRate() const;
    float getEp() const;
};