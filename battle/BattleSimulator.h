#pragma once

#include <vector>

#include "BattleContext.h"
#include "..\character\Character.h"
#include "..\enemy\Enemy.h"

// @class BattleSimulator : 行動の仲介

class BattleSimulator{
public: 
    BattleSimulator();
    void ProcessCharacter(Character* c, int input, int selectEnemy, BattleContext& ctx);

    //SP管理
    bool canUseSkill();     // SPが１以上かどうかを確認
    void gainSP();          // SPを与える
    void consumeSP();       // SPを消費する
    
    void removeDeadEnemy(BattleContext& ctx); //敵の削除
    int skillPoints;
        
    
};

