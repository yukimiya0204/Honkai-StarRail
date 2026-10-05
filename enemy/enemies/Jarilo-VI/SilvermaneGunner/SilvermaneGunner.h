#pragma once

#include "..\..\..\Enemy.h"

class SilvermaneGunner : public Enemy {
public:
    SilvermaneGunner();
    ~SilvermaneGunner() override;

    void act(BattleContext& ctx) override;
    void Piercing_Grenade(Character& c, BattleContext& ctx);

};



