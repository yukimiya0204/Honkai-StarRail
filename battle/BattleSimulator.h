#pragma once



#include <vector>
#include "../character/Character.h"
#include "../enemy/Enemy.h"
class ActionPoints;

class BattleSimulator{
public: 
    BattleSimulator();
    void ProcessCharacter(Character* c, int input, int selectEnemy, std::vector<Enemy*>& enemies, std::vector<Character*>& party);
    void returnTarget(Character* c, int input, int selectEnemy,
         std::vector<Enemy*>& enemies, std::vector<Character*>& party,
         std::vector<Enemy*>& targetEnemies);
    
    void ProcessEnemy(Enemy* e);

    //SP管理
    bool canUseSkill();
    void gainSP();
    void consumeSP();
    
    void removeDeadEnemy(std::vector<Enemy*>& enemies, ActionPoints& ap);
    // 選択した敵とその隣接敵を返す
    std::vector<Enemy*> getAdjacentTargets(Enemy* e, std::vector<Enemy*>& enemies, int selectEnemy);
    std::vector<Character*> getAdjacentCharacters(Character* c,std::vector<Character*>& party, int selectEnemy);
    int SkillPoints;
        
    
};

//Start
//速度計算
//速度が小さいキャラクターを選択
//味方の時と敵の時で分担
/*味方の時
味方のバフとデバフのターン数を減らす
そのキャラの選択肢を表示
カーソルを表示　選択肢は二つ　通常攻撃か戦闘スキル
＊戦闘スキルの時はspの数をチェックする

選択した攻撃の処理を行う
敵のダメージを計算
ダメージを適用
敵の生死判定
勝利判定
Startに戻る
*/
//敵の時
/*
バフとデバフを１ターン減らす
その敵の選択肢はAIが選択
選択した処理を行う
味方に処理のダメージを適用する

*/
