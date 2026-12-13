#pragma once

class Character;

// @class BattleSimulator : 行動の仲介
//@class : BattleSimulator :
//
//@class : detail
// @@
//
//@class public
// @func : ProcessCharacter : 選択肢によって計算を分岐
// @func : canUseSkill : SPが１以上かどうかを確認
// @func : gainSP : SPを与える
// @func : consumeSP : SPを消費する
// @func : removeDeadEnemy : 敵の削除

class BattleSimulator{
public: 
    BattleSimulator();
    void ProcessCharacter(Character* c, int input, int selectEnemy);

    bool canUseSkill();     
    void gainSP();         
    void consumeSP();       
    
    void removeDeadEnemy(); 
    int skillPoints;
};

