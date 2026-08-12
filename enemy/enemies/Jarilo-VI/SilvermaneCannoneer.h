#pragma once

#include "../../Enemy.h"

enum{
    BARRAGE,
    COVERINGSUPPORT,
    SILVERMANECANNONEER_MAX
};

class SilvermaneCannoneer : public Enemy {
public:
    SilvermaneCannoneer();
    ~SilvermaneCannoneer() override;

    void act(BattleContext& ctx) override;
    void followUp(Character& target, BattleContext& ctx, int select) override;
    void Barrage(BattleContext& ctx, int idx);
    void CoveringSupport(BattleContext& ctx, int idx);

};

