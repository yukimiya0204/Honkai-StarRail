#pragma once

#include "../../LightCone.h"

class WeWillMeetAgain : public LightCone {
public:
    WeWillMeetAgain(int rank);
    void onEquip(Character* character) override;
    void onBasicAttackEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& enemies) override;
    void onSkillEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& enemies) override;
private:
    float getAdditionalDmgRate() const;
    void applyAdditionalDmg(Character* character, BattleContext& ctx, std::vector<Enemy*>& enemies);
    std::vector<float*> elementStatus(Character* character, Enemy* enemy);
};