#ifdef _WIN32
#include <windows.h>
#endif

#include <iostream>
#include <conio.h>
#include <vector>
#include <memory>
#include <sstream>
#include <cstdlib>
#include <ctime> 

#include "ui.h"
#include "character/Character.h"
#include "character/CharacterFactory.h"
#include "enemy/enemies/AutomatonBeetle.h"
#include "battle/ActionPoints.h"
#include "battle/BattleSimulator.h"
#include "lightcone/LightCone.h"
#include "battle/BattleContext.h"




//-----------------------
//タイトル画面
//------------------
static void showTitle(){
    drawSeparator('=');
    std::cout << "   STAR RAIL  -  BATTLE SIMULATOR\n";
    drawSeparator('=');
}
//---------------------------
//メイン関数
///--------------------------
int main(){
    SetConsoleOutputCP(CP_UTF8);  
    srand((unsigned)time(nullptr));
    showTitle();
    //パーティ生成
    std::vector<Character*> party =
    CharacterFactory::createParty({
        "Himeko"
    });

    //敵パーティ生成
    std::vector<Enemy*> enemies;    
    enemies.push_back(new AutomatonBeetle());
    enemies.push_back(new AutomatonBeetle());
    
    for(int i = 0; i < (int)enemies.size(); i++){
    enemies[i]->id = ENEMY_ID_BASE + i;  
    }
    //ステータス表示選択
    drawCharacterDetail(party, enemies);

    ActionPoints ap;

    for(auto& c : party) ap.Add_Character(c);
    for(auto& e : enemies) ap.Add_Enemy(e);

    BattleSimulator sim;
    // BattleContext に全部まとめる
    BattleContext ctx{ party, enemies, sim, ap };   
    
    int MaxCount = 100;
    int Count = 0;
    /*
    printf("[DEBUG] 戦闘ループ開始\n");
    printf("[DEBUG] party.size() = %zu\n", party.size());
    printf("[DEBUG] enemies.size() = %zu\n", enemies.size());

    for(auto& c : party){
        printf("[DEBUG] %s lightCone=%s\n",
        c->name.c_str(), c->lightCone->classkey);
    }
    */

    _getch();
    while(Count < MaxCount){
        
        if(enemies.empty()){
            printf("勝利\n");
            break;
        }

        TurnUnit* next = ap.getNext();

        if(!next){
            ap.ActionPoints_plus();
            ap.ActionValue_calc();
            continue;
        }

        Count++;
        system("cls");
        if(next->isCharacter){

            Character* c = (Character*)next->unit;
            c->tickBuffs();
            if(Status_isAlive(&c->status)){
                if(c->path == c->lightCone->path){
                    c->lightCone->onTurnStart(c, ctx, c->targetEnemies);//ターン開始時
                }
                
               
                //ProcessCharacter関数

                drawCharacterSelect(c, enemies, party, sim);
            }

            sim.removeDeadEnemy(enemies, ap);
            _getch();
            
        }else{
            Enemy* e = (Enemy*)next->unit;
            if(Status_isAlive(&e->status)){
                //その敵の行動
                e->tickBuffs(ctx);
                std::cout << e->name << "の行動" << "\n";
                e->act(party, enemies);
            }
                //ProcessEnemy関数
            _getch();
        }

        //ターン終了後のバフ　デバフ処理関数
  

        ap.ActionPoint_reset(next);
        ap.ActionPoints_plus();
        ap.ActionValue_calc();

      
    }
        //デバック用　ターン終了
        printf("finish battle\n");


    return 0;
}