#pragma once

#include "..\..\LightCone.h"

class TheForeverVictual : public LightCone {
public:
    TheForeverVictual(int rank);
    void onEquip(BattleContext& ctx) override;
    void onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select) override;
private:
    float getAtk1Boost() const;
    float getAtk2Boost() const;
    int stackCount = 0;
    int threshold = 3;
};