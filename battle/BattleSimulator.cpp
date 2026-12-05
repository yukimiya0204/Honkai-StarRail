#include "BattleSimulator.h"

#include "BattleContext.h"
#include "ActionPoints.h"
#include "..\loader\JsonLoader.h"
#include "..\character\characters\destruction\Blade\Blade.h"
#include "..\character\Character.h"


//コンストラクタ
BattleSimulator::BattleSimulator()
    :skillPoints(0)
    {

    }
//SPを追加する
void BattleSimulator::gainSP(){
    if(skillPoints < MAX_SKILL_POINTS) skillPoints++;
};

//SPの有無をチェックする
bool BattleSimulator::canUseSkill(){
    return skillPoints >= 1;
};
//SPの値を減らす。
void BattleSimulator::consumeSP(){
    if(skillPoints >= 1) skillPoints--;
};

//----------------------------------------
//キャラクターごとの通常攻撃と戦闘スキルの処理
//----------------------------------------

void BattleSimulator::ProcessCharacter(Character* c, int input, int selectEnemy){

    std::vector<Enemy*>& enemies = g_ctx->getEnemies();
    std::vector<Character*>& party = g_ctx->getParty();
    
    printf("[%s]のターン", c->status.name.c_str());

    switch (input)
    {
    case 'b':   
    {
        Enemy* target = enemies[selectEnemy];
        c->useBasicAttack(*target, selectEnemy);
        if(c->status.name == "Blade")
        {
            Blade* blade = dynamic_cast<Blade*>(c);
            if(blade->isHellscape()) break;
            gainSP();
            printf("[SPを追加した] %d / %d\n", skillPoints, MAX_SKILL_POINTS);
        }
        else
        {
            gainSP();            //通常攻撃でSPを回復
            printf("[SPを追加した] %d / %d\n", skillPoints, MAX_SKILL_POINTS);    
        }
        break;
    }
    case 'e':   
    {
        Enemy* target = enemies[selectEnemy];
        if(canUseSkill())
        { 
            c->useSkill(*target, selectEnemy);
            consumeSP();
            printf("[%s] SP残り: %d\n", c->status.name.c_str(), skillPoints);   //残りSPを表示    
        }
        break; 
    }
    case 'c':   
    {
        Character* targetChar = party[selectEnemy];
        if(canUseSkill())
        { 
            c->useSkillToCharacter(*targetChar, selectEnemy);
            consumeSP();
            printf("[%s] SP残り: %d\n", c->status.name.c_str(), skillPoints);  //残りSPを表示    
        }   
        break;
    }
    default:
        break;
    }
    
    c->tickBuffsOwnTurn();
}

//敵が倒されたかどうかを確認し、倒されていれば削除する
void BattleSimulator::removeDeadEnemy(){
    std::vector<Enemy*>& enemies = g_ctx->getEnemies();
    ActionPoints& ap = g_ctx->getActionPoints();

    
    for(int i = (int)enemies.size() - 1; i >= 0; i--){
        if(!Status_isAlive(&enemies[i]->status)){
            printf("[%s]を倒した\n", enemies[i]->name.c_str());
            //ActionPointsから削除
            ap.removeUnit(enemies[i]);
            delete enemies[i];  
            enemies.erase(enemies.begin() + i);
            
        }
    }
}




