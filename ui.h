#pragma once

#include <vector>
#include <memory>
#include <string>



class BattleSimulator;
class BattleContext;
class Character;
class Enemy;
//---------------------
//コマンドの名前
//---------------------
enum {
    COMMAND_PARTYINFO,
    COMMAND_ENEMYINFO,
    COMMAND_INFO_MAX
};

enum{
    COMMAND_SKILL_ATTACK,
    COMMAND_SKILL_SKILL,
    COMMAND_SKILL_MAX
};


//------------------------
//区切り線
//-----------------------
void drawSeparator(char ch = '=', int width = 30);

void drawCharacterDetail(std::vector<Character*> party, 
    std::vector<Enemy*> enemies);

void drawCharacterStatus(std::vector<Character*> party,
    std::vector<Enemy*> enemies);

void drawCharacterSelect(Character* c,
                        std::vector<Enemy*> enemies, 
                        std::vector<Character*> party,
                        BattleSimulator& sim, BattleContext& ctx);