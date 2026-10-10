#pragma once

#include "..\..\LightCone.h"

class WeWillMeetAgain : public LightCone {
public:
    WeWillMeetAgain(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select) override;
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& enemies, int select) override;
private:
    float getAdditionalDmgRate() const;
    void applyAdditionalDmg(BattleContext& ctx, std::vector<Enemy*>& enemies);
    std::vector<float*> elementStatus(BattleContext& ctx, Enemy* enemy);
};