#include <cstdio>

#include "NightOnTheMilkyWay.h"
#include "../../../character/Character.h"
#include "../../../enemy/Enemy.h"
#include "../../../common/DoTCalc.h"


NightOnTheMilkyWay::NightOnTheMilkyWay(int rank) {
    id         = LIGHTCONE_ID_Night_On_The_Milky_Way; 
    name       = "銀河鉄道の夜";
    classkey   = "NightOnTheMilkyWay";
    this->rank = rank;
    path       = PATH_ERUDITION;

    AttackBoost = getAttackBoost();
    DmgBoost = getDmgBoost();
    
    CurrentStacks = 0;
}

float NightOnTheMilkyWay::getAttackBoost() const {
    const float table[] = {0.09f, 0.105f, 0.12f, 0.135f, 0.15f};
    return table[rank - 1];
}

float NightOnTheMilkyWay::getDmgBoost() const {
    const float table [] = {0.30f, 0.35f, 0.40f, 0.45f, 0.50f};
    return table[rank - 1];
}

void NightOnTheMilkyWay::onTurnStart(Character* character, std::vector<Enemy*>& enemies){

    DebugPrintBefore(character);  

    if(CurrentStacks > 0){
        character->status.AtkBoost -= getAttackBoost() * CurrentStacks;
        character->Status_Atk_calc(true);
        CurrentStacks = 0;
    }

    int enemysize = enemies.size();
    for(int i = 0; i < enemysize; i++){
        character->status.AtkBoost += getAttackBoost();
        character->Status_Atk_calc(true);
        CurrentStacks++;
        if(CurrentStacks >= 5) CurrentStacks = 5;
    }
    for(int i = 0; i < enemysize; i++){
        if(enemies[i]->isToughnessBreak()){

            BuffEntry buff;
            buff.type     = BUFF_DMG_ALL_UP;
            buff.either   = BUFF;
            buff.buffId   = BUFFID_HIMEKOLIGHTCONE_DMG_ALL_UP;
            buff.value    = getDmgBoost();
            buff.duration = 1;
            buff.sourceId = character->id;   // NightOnTheMilkyWay固有のID
            buff.durationType = DURATION_TYPE_TURN;

            // 同じ光円錐からの同じバフだけ上書き
            character->removeBuffByBuffId(buff.buffId, buff.sourceId);
            character->addBuff(buff);
            character->applyBuffEffect(buff);
            break;
        }
    }

    DebugPrintAfter(character);
    

}

void NightOnTheMilkyWay::onBreakEff(Character* character, std::vector<Enemy*>& enemies){
    
}

void NightOnTheMilkyWay::DebugPrintBefore(Character* character){
     //デバック用 最終的に反映される前のステータスを表示する
    printf("反映前[%s]: AtkBoost: %.3f\nBasicBoost: %.3f\nSkillBoost: %.3f\nUltBoost: %.3f\n", name.c_str(), character->status.AtkBoost,
    character->status.Basic_DMG_Boost, character->status.Skill_DMG_Boost,
    character->status.Ult_DMG_Boost);
}

void NightOnTheMilkyWay::DebugPrintAfter(Character* character){
      //デバック用 最終的に反映されるステータスを表示する
     printf("反映後[%s]: AtkBoost: %.3f\nBasicBoost: %.3f\nSkillBoost: %.3f\nUltBoost: %.3f\n", name.c_str(), character->status.AtkBoost,
    character->status.Basic_DMG_Boost, character->status.Skill_DMG_Boost,
    character->status.Ult_DMG_Boost);
};