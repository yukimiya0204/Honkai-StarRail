#pragma once

#include "..\..\..\Enemy.h"

enum{
    VERTICALSTRIKE,
    SELEFHEALINGMODULE,
    AUTOMATONHOUND_MAX
};

class AutomatonHound : public Enemy {
public:
    AutomatonHound();
    ~AutomatonHound() override;

    void act(BattleContext& ctx) override;
    void VerticalStrike(BattleContext& ctx);
    void SelfHealingModule(BattleContext& ctx);
    
private:
   

    
};
