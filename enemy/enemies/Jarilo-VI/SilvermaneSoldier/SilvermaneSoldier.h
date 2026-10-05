
#pragma once

#include "..\..\..\Enemy.h"

class SilvermaneSoldier : public Enemy {
public:
    SilvermaneSoldier();
    ~SilvermaneSoldier() override;

    void act(BattleContext& ctx) override;
    void TirelessCharge(Character& c, BattleContext& ctx); 

};

