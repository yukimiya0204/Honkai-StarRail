#pragma once

#include <vector>

#include "BattleContext.h"

class BattleSimulator{
public: 
    BattleSimulator();
    void ProcessCharacter(Character* c, int input, int selectEnemy, BattleContext& ctx);

    //SP管理
    bool canUseSkill();
    void gainSP();
    void consumeSP();
    
    void removeDeadEnemy(BattleContext& ctx);
    int SkillPoints;
        
    
};

