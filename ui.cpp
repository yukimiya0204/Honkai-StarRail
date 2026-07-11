#include <iostream>
#include <string>

#ifndef __EMSCRIPTEN__
#include <conio.h>
#endif

#include "ui.h"
#include "character/Character.h"
#include "enemy/Enemy.h"
#include "battle/BattleSimulator.h"


//========================
//文字chを連続表示させる
//========================
void drawSeparator(char ch, int width){
    std::cout << std::string(width, ch) << "\n";
}
//==============================
//パーティと敵パーティの詳細を表示する
//==============================
void drawCharacterDetail(std::vector<Character*> party, 
    std::vector<Enemy*> enemies){
    int cursor = 0;
    bool a = true;
    const char* names_Detail[COMMAND_INFO_MAX] = {
                "キャラクターステータス詳細",
                "敵ステータス詳細"
            };
    _getch();

    while(a){
        while(1){
            //system("cls");
            

            drawSeparator('=');
            std::cout << "キャラクター詳細画面\n"
                         "       選択画面    \n";
            drawSeparator('=');

            for(int i = 0; i < COMMAND_INFO_MAX;i++){
                std::cout << (i == cursor ? "＞" : "  ");//カーソル
                std::cout << names_Detail[i] << "\n";
            }

            int ch = _getch();
            if(ch == 102)
                break;
            switch(ch){
                case 'w':   cursor--; break;
                case 's':   cursor++; break;
            }

            cursor = (COMMAND_INFO_MAX + cursor) % COMMAND_INFO_MAX;
        }

        switch(cursor){
            case COMMAND_PARTYINFO : printf("\n--- パーティステータス ---\n");
                for (Character* c : party) {
                c->printStatus();
                }
                _getch();
                break;
            case COMMAND_ENEMYINFO : printf("\n--- 敵ステータス ---\n");
                for (Enemy* e : enemies) {
                e->printStatus();
                printf("\n");
                }
                _getch();
                break;
            default :
                break;
        }
        int emergency = _getch();
        if(emergency == 102){
            a = false;
        }
    }

}

//=============================
//現時点でのhp　epを確認する
//=============================
void drawCharacterStatus(std::vector<Character*> party,
    std::vector<Enemy*> enemies)
{
    for(auto& e : enemies){
        printf("[%s] HP: %d / %d | ",
            e->name.c_str(),
            e->status.CurrentHp, 
            e->status.MaxHp);
        printf("靭性: %d / %d\n",
            e->status.Toughness, 
            e->status.MaxToughness);
    }

    for(auto& c : party){
        printf("[%s] HP: %d / %d | ",
            c->name.c_str(),
            c->status.CurrentHp, 
            c->status.MaxHp);
        printf("EP: %d / %d\n",
            (int)c->status.CurrentEP,
            (int)c->status.MaxEP);
    }


}

//==============================
//パーティと敵パーティの選択肢を表示する
//==============================
void drawCharacterSelect(Character* c, std::vector<Enemy*> enemies, std::vector<Character*> party, BattleSimulator& sim)
{   
    //system("cls");   
   
    
    int cursor = 113;//qの10進数
    int selectEnemy = 0;
    int enemysize = (int)enemies.size();  
    const char* names_Select[COMMAND_SKILL_MAX] = {
                "通常攻撃",
                "戦闘スキル"
            };

    while (1)
    {
        system("cls");
         //そのキャラの行動
        std::cout << c->name << "の行動" <<"\n";
        c->lightCone->DebugPrintBefore(c);
        printf("%.2f\n", c->status.Basic_DMG_Boost);
        drawCharacterStatus(party, enemies);
        printf("SP: %d / %d\n", sim.SkillPoints, MAX_SKILL_POINTS);
        for(int i = 0; i < enemysize; i++){
            std::cout << (selectEnemy == i ? "＞" : "  ");
            std::cout << enemies[i]->name << "  ";
        }

        std::cout << "\n";
        for(int i = 0; i < COMMAND_SKILL_MAX;i++){
            std::cout << (cursor == 113 && i == 0 ? "＞" : "  ");//q
            std::cout << (cursor == 101 && i == 1 ? "＞" : "  ");//e
            std::cout << names_Select[i] << "\n";
        }
        //入力に対しての場合分け処理

        int ch = _getch();
        
        if(ch == 99){//c 
            printf("[c]\n");
            break;//緊急脱出
        }


        //targetカーソル移動
        switch(ch){
            case 97: selectEnemy--; //a
                printf("[a]\n");
                break;
            case 100: selectEnemy++; //d
                printf("[d]\n");
                break;
            case 49: if((int)party.size() > 0 && party[0]->canUseUltimate()){
                party[0]->useUltimate(enemies);
                
                _getch();}
                //drawCharacterSelect(c, enemies, party, sim);
                break;
            
            case 50: if((int)party.size() > 1 && party[1]->canUseUltimate()){
                party[1]->useUltimate(enemies);
                _getch();}
                //drawCharacterSelect(c, enemies, party, sim);
                break;
            
             case 51: if((int)party.size() > 2 && party[2]->canUseUltimate()){
                party[2]->useUltimate(enemies);
                _getch();}
                //drawCharacterSelect(c, enemies, party, sim);
                break;
            
             case 52: if((int)party.size() > 3 && party[3]->canUseUltimate()){
                party[3]->useUltimate(enemies);
                _getch();}
                //drawCharacterSelect(c, enemies, party, sim);
                break;
            
        }
        if(ch == cursor && ch == 101 && sim.SkillPoints <= 0){
            printf("[SPが足りない] %d / %d(Enterで次に進む)\n", sim.SkillPoints,MAX_SKILL_POINTS);
            _getch();
            drawCharacterSelect(c,enemies,party, sim);
            break;
            }
        if(ch == cursor){    
            sim.ProcessCharacter(c, cursor, selectEnemy, enemies); 
            break;
        }
        
        //入力をカーソルに更新する。
        if(ch == 113 || ch == 101)  cursor = ch;
        
       
        selectEnemy = (enemysize + selectEnemy) % enemysize;
        
    }
    
    
}