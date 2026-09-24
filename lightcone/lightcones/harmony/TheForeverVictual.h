#pragma once

#include "../../LightCone.h"

class TheForeverVictual : public LightCone {
public:
    TheForeverVictual(int rank);
    void onEquip(Character* character) override;
    void onSkill(Character* character, BattleContext& ctx, std::vector<Enemy*>& targetEnemies) override;
private:
    float getAtk1Boost() const;
    float getAtk2Boost() const;
    int stackCount = 0;
    int threshold = 3;
};