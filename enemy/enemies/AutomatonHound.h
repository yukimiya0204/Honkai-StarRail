#pragma once

#include "../Enemy.h"

enum{
    VERTICALSTRIKE,
    SELEFHEALINGMODULE,
    AUTOMATONHOUND_MAX
};

class AutomatonHound : public Enemy {
public:
    AutomatonHound();
    ~AutomatonHound() override;

    void act(std::vector<Character*>& party, std::vector<Enemy*>& enemies) override;
    void IfKilledEnemy(std::vector<Character*>& party, std::vector<Enemy*>& enemies) override;
    void VerticalStrike(std::vector<Character*>& party, std::vector<Enemy*>& enemies);
    void SelfHealingModule(std::vector<Character*>& party, std::vector<Enemy*>& enemies);
    
private:
   

    
};
