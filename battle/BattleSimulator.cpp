#include "BattleSimulator.h"
#include "ActionPoints.h"
#include "../loader/JsonLoader.h"

//コンストラクタ
BattleSimulator::BattleSimulator()
    :SkillPoints(0)
    {

    }
//SPを追加する
void BattleSimulator::gainSP(){
    if(SkillPoints < MAX_SKILL_POINTS) SkillPoints++;
};
//SPの有無をチェックする
bool BattleSimulator::canUseSkill(){
    return SkillPoints >= 1;
};
//SPの値を減らす。
void BattleSimulator::consumeSP(){
    if(SkillPoints >= 1) SkillPoints--;
};

//通常の場合　通常攻撃　と　戦闘スキル
void BattleSimulator::ProcessCharacter(Character* c, int input, int selectEnemy, 
    std::vector<Enemy*>& enemies, std::vector<Character*>& party){
    Enemy* target = enemies[selectEnemy];
    
    printf("[%s]のターン", c->name.c_str());

    switch (input)
    {
    case 'q':   c->useBasicAttack(*target, enemies, party, selectEnemy);
                //通常攻撃でSPを回復
                printf("[gainSP]前\n");
                gainSP();
                printf("[SPを追加した] %d / %d\n", SkillPoints, MAX_SKILL_POINTS);
                
        break;
    case 'e':   if(canUseSkill()){ 
                    c->useSkill(*target, enemies, party,selectEnemy);
                    consumeSP();
                     //残りSPを表示
                    printf("[%s] SP残り: %d\n", c->name.c_str(), SkillPoints);      
                }
                //SPを減らす
              
        break;
    default:
        break;
    }
    
    c->tickBuffsOwnTurn();
    
}

void BattleSimulator::removeDeadEnemy(
    std::vector<Enemy*>& enemies,
    ActionPoints& ap
){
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

std::vector<Enemy*> BattleSimulator::getAdjacentTargets(Enemy* e,
     std::vector<Enemy*>& enemies, int selectEnemy)
{
    std::vector<Enemy*> targets;
    int size = (int)enemies.size();

    if(selectEnemy -1 >= 0){
        targets.push_back(enemies[selectEnemy - 1]);
    }

    if(selectEnemy + 1 < size){
        targets.push_back(enemies[selectEnemy + 1]);
    }
    
    return targets;
}

std::vector<Character*> BattleSimulator::getAdjacentCharacters(Character* c,
     std::vector<Character*>& party, int selectEnemy)
{
    std::vector<Character*> targets;
    int size = (int)party.size();

    if(selectEnemy -1 >= 0){
        targets.push_back(party[selectEnemy - 1]);
    }

    if(selectEnemy + 1 < size){
        targets.push_back(party[selectEnemy + 1]);
    }
    
    return targets;
}


//通常攻撃とスキルによる攻撃を受ける敵の配列　ultは別
void BattleSimulator::returnTarget(Character* c, int input, int selectEnemy, 
    std::vector<Enemy*>& enemies, std::vector<Character*>& party,
    std::vector<Enemy*>& targetEnemies){
        printf("a\n");
        printf("c : %d nametoid : %d\n", c->id, JsonLoader::nameToId("Seele"));
        printf("[returnTarget] %s\n", enemies[selectEnemy]->name.c_str());
    
    //ゼーレ
        if(c->id == JsonLoader::nameToId("Seele") && input == 'q'){
        targetEnemies.push_back(enemies[selectEnemy]);
        printf("c : %d nametoid : %d\n", c->id, JsonLoader::nameToId("Seele"));
        if(targetEnemies.empty()){
            printf("[returnTarget] empty\n");
        }else{
            printf("[returnTarget] %s\n", enemies[selectEnemy]->name.c_str());
        }
        if(enemies[selectEnemy] == nullptr){
            printf("[returnTarget] enemy empty\n");
        }
        return;
    }else if(c->id == JsonLoader::nameToId("Seele") && input == 'e'){
        targetEnemies.push_back(enemies[selectEnemy]);
        printf("c : %d nametoid : %d\n", c->id, JsonLoader::nameToId("Seele"));
        if(targetEnemies.empty()){
            printf("[returnTarget] empty\n");
        }
        if(enemies[selectEnemy] == nullptr){
            printf("[returnTarget] enemy empty\n");
        }
        return ;
    //姫子
    }else if(c->id == JsonLoader::nameToId("Himeko") && input == 'q'){
        targetEnemies.push_back(enemies[selectEnemy]);
        return ;
    }else if(c->id == JsonLoader::nameToId("Himeko") && input == 'e'){
        targetEnemies.push_back(enemies[selectEnemy]);
        targetEnemies = getAdjacentTargets(enemies[selectEnemy], enemies, selectEnemy);
        return ;
    }else{
        return ;
    }
}