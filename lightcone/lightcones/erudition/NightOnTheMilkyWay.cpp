#include <cstdio>

#include "NightOnTheMilkyWay.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\damage\damageCalcs\DotCalc\DoTCalc.h"
#include "..\..\..\battle\BattleContext.h"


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

void NightOnTheMilkyWay::onTurnStart(BattleContext& ctx){
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    DebugPrintBefore(ctx);  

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

    DebugPrintAfter(ctx);
    

}

void NightOnTheMilkyWay::onWarmerBreakEff(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select){
    Character* character = ctx.getCharacterByLightCone(*this);

            printf("[onBreakEff] buff前\n");

            BuffEntry buff;
            buff.sourceId = character->id;
            buff.either   = BUFF;
            buff.buffId   = BUFFID_HIMEKOLIGHTCONE_DMG_ALL_UP;   
            buff.type     = BUFF_ALL_DMG_UP;
            buff.isSkill  =false;
            buff.isDoT = false;
            buff.value    = getDmgBoost();
            buff.duration = 1;
            buff.stack = 0;
            buff.durationType = DURATION_TYPE_TURN;

            // 同じ光円錐からの同じバフだけ上書き
            character->removeBuffByBuffId(buff.buffId);
            character->addBuff(buff);
}

void NightOnTheMilkyWay::DebugPrintBefore(BattleContext& ctx){
    Character* character = ctx.getCharacterByLightCone(*this);
     //デバック用 最終的に反映される前のステータスを表示する
    printf("[NightOnTheMilkyWay]反映前[%s]: AtkBoost: %.3f\nBasicBoost: %.3f\nSkillBoost: %.3f\nUltBoost: %.3f\n", name.c_str(), character->status.AtkBoost,
    character->status.Basic_DMG_Boost, character->status.Skill_DMG_Boost,
    character->status.Ult_DMG_Boost);
}

void NightOnTheMilkyWay::DebugPrintAfter(BattleContext& ctx){
    Character* character = ctx.getCharacterByLightCone(*this);
      //デバック用 最終的に反映されるステータスを表示する
     printf("[NightOnTheMilkyWay]反映後[%s]: AtkBoost: %.3f\nBasicBoost: %.3f\nSkillBoost: %.3f\nUltBoost: %.3f\n", name.c_str(), character->status.AtkBoost,
    character->status.Basic_DMG_Boost, character->status.Skill_DMG_Boost,
    character->status.Ult_DMG_Boost);
};