#include <cstdio>

#include "InTheNight.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\loader\JsonLoader.h"
#include "..\..\..\battle\BattleContext.h"


InTheNight::InTheNight(int rank) {
    id = LIGHTCONE_ID_In_The_Night;
    name       = "夜の帳の中で";
    classkey   = "InTheNight";
    this->rank = rank;
    path       = PATH_THEHUNT;

    basicAttackBoost = getDmgBoost();
    skillAttackBoost = getDmgBoost();
    ultCritDmgBoost  = getCritDmgBoost();
    
    CurrentStacks = 0;
}

// 重畳数に応じたブースト値（1〜5段階）
float InTheNight::getDmgBoost() const {
    // 重畳1: 6%, 2: 7%, 3: 8%, 4: 9%, 5: 10%
    const float table[] = { 0.06f, 0.07f, 0.08f, 0.09f, 0.10f };
    return table[rank - 1];
}

float InTheNight::getCritRateBoost() const {
    //重曹1: 18%, 2: 21%, 3: 24%, 4: 27%, 5: 30%
    const float table[] = {0.18f, 0.21f, 0.24f, 0.27f, 0.30f};
    return table[rank - 1];
}

float InTheNight::getCritDmgBoost() const {
    //重曹1: 12%, 2: 14%, 3: 16%, 4: 18%, 5: 20%
    const float table[] = {0.12f, 0.14f, 0.16f, 0.18f, 0.20f};
    return table[rank - 1];
}

void InTheNight::onEquip(BattleContext& ctx){
    Character* character = ctx.getCharacterByLightCone(*this);
    character->status.CritRate += getCritRateBoost();
}

void InTheNight::onBasicAttack(BattleContext& ctx, std::vector<Enemy*>&, int select){
    Character* character = ctx.getCharacterByLightCone(*this);
    printf("[%s]バフ前通常与ダメージ %.2f\n", character->status.name.c_str(),character->status.Basic_DMG_Boost);

    if(CurrentStacks > 0){
        character->status.Basic_DMG_Boost -= basicAttackBoost * CurrentStacks;
        character->status.Skill_DMG_Boost -= skillAttackBoost * CurrentStacks;
        CurrentStacks = 0;
    }

    if(character->status.Spd >= 100){
       int NewStacks = (character->status.Spd - 100) / 10;

       if(NewStacks > 6){
        NewStacks = 6;
       }

       if(NewStacks > 0){
        character->status.Basic_DMG_Boost += basicAttackBoost * NewStacks;
        character->status.Skill_DMG_Boost += skillAttackBoost * NewStacks;
        CurrentStacks = NewStacks;
       }
    }
    printf("[%s]バフ後通常与ダメージ %.2f\n", character->status.name.c_str(),character->status.Basic_DMG_Boost);
    
}

void InTheNight::onSkill(BattleContext& ctx, std::vector<Enemy*>&, int select) {
    Character* character = ctx.getCharacterByLightCone(*this);
     printf("[%s]バフ前スキル与ダメージ %.2f", character->status.name.c_str(),character->status.Skill_DMG_Boost);
    if(CurrentStacks > 0){
        character->status.Basic_DMG_Boost -= basicAttackBoost * CurrentStacks;
        character->status.Skill_DMG_Boost -= skillAttackBoost * CurrentStacks;
        CurrentStacks = 0;
    }

    if(character->status.Spd >= 100){
       int NewStacks = (character->status.Spd - 100) / 10;

       if(NewStacks > 6){
        NewStacks = 6;
       }

       if(NewStacks > 0){
        character->status.Basic_DMG_Boost += basicAttackBoost * NewStacks;
        character->status.Skill_DMG_Boost += skillAttackBoost * NewStacks;
        CurrentStacks = NewStacks;
       }
    printf("[%s]バフ後スキル与ダメージ %.2f", character->status.name.c_str(),character->status.Skill_DMG_Boost);
    }
}


void InTheNight::onUltimate(BattleContext& ctx, std::vector<Enemy*>&, int select) {
    Character* character = ctx.getCharacterByLightCone(*this);
    printf("[%s]バフ前会心ダメージ %.2f", character->status.name.c_str(),character->status.CritDmg);
    if(character->status.Spd >= 100){
       int NewStacks = (character->status.Spd - 100) / 10;

       if(NewStacks > 6){
        NewStacks = 6;
       }

       if(NewStacks > 0){
        character->status.CritDmg += ultCritDmgBoost * NewStacks;
        CurrentStacks = NewStacks;
       }
    }
    printf("[%s]バフ後会心ダメージ %.2f", character->status.name.c_str(),character->status.CritDmg);
    
}

void InTheNight::onUltimateEnd(BattleContext& ctx, std::vector<Enemy*>&, int select){
    Character* character = ctx.getCharacterByLightCone(*this);
    if(CurrentStacks > 0){
        character->status.CritDmg -= ultCritDmgBoost * CurrentStacks;
        CurrentStacks = 0;  
    }
}

