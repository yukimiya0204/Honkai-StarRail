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
    mTable.Inititalize(&this->rank);
    path       = PATH_ERUDITION;

    
}





void NightOnTheMilkyWay::onTurnStart(BattleContext& ctx, CharacterID characterId){
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Enemy*>& enemies = ctx.getEnemies();

    DebugPrintBefore(ctx);  

    if(mTable.getCurrentStacks() > 0){
        character->status.AtkBoost -= mTable.getAttackBoostTables() * mTable.getCurrentStacks();
        character->Status_Atk_calc(true);
        mTable.getCurrentStacks() = 0;
    }

    int enemysize = enemies.size();
    for(int i = 0; i < enemysize; i++){
        character->status.AtkBoost += mTable.getAttackBoostTables();
        character->Status_Atk_calc(true);
        mTable.getCurrentStacks()++;
        if(mTable.getCurrentStacks() >= 5) mTable.getCurrentStacks() = 5;
    }

    DebugPrintAfter(ctx);
    

}

void NightOnTheMilkyWay::onWarmerBreakEff(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId){
    Character* character = ctx.getCharacterByLightCone(*this);

            printf("[onBreakEff] buff前\n");

            BuffEntry buff;
            buff.sourceId = character->id;
            buff.either   = BUFF;
            buff.buffId   = BUFFID_HIMEKOLIGHTCONE_DMG_ALL_UP;   
            buff.type     = BUFF_ALL_DMG_UP;
            buff.isSkill  =false;
            buff.isDoT = false;
            buff.value    = mTable.getDmgBoostTables();
            buff.duration = 1;
            buff.stack = 0;
            buff.durationType = DURATION_TYPE_TURN;

            // 同じ光円錐からの同じバフだけ上書き
            character->removeBuffByBuffId(buff.buffId);
            character->addBuff(buff);
}

void NightOnTheMilkyWay::DebugPrintBefore(BattleContext& ctx, CharacterID characterId){
    Character* character = ctx.getCharacterByLightCone(*this);
     //デバック用 最終的に反映される前のステータスを表示する
    printf("[NightOnTheMilkyWay]反映前[%s]: AtkBoost: %.3f\nBasicBoost: %.3f\nSkillBoost: %.3f\nUltBoost: %.3f\n", name.c_str(), character->status.AtkBoost,
    character->status.Basic_DMG_Boost, character->status.Skill_DMG_Boost,
    character->status.Ult_DMG_Boost);
}

void NightOnTheMilkyWay::DebugPrintAfter(BattleContext& ctx, CharacterID characterId){
    Character* character = ctx.getCharacterByLightCone(*this);
      //デバック用 最終的に反映されるステータスを表示する
     printf("[NightOnTheMilkyWay]反映後[%s]: AtkBoost: %.3f\nBasicBoost: %.3f\nSkillBoost: %.3f\nUltBoost: %.3f\n", name.c_str(), character->status.AtkBoost,
    character->status.Basic_DMG_Boost, character->status.Skill_DMG_Boost,
    character->status.Ult_DMG_Boost);
};