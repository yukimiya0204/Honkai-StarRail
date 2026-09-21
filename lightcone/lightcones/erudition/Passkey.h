#pragma once

#include "../../LightCone.h"

class Passkey : public LightCone {
public:
    Passkey(int rank);
    void onSkillEnd(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
    void onEquip(Character* character) override;

private:
    float getEP() const;
};
