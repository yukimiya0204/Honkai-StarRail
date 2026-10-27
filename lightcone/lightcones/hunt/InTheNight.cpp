#include <cstdio>

#include "InTheNight.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\loader\JsonLoader.h"
#include "..\..\..\battle\BattleContext.h"


InTheNight::InTheNight(int rank) {
    id = lightcone_ID_In_The_Night;
    name       = "夜の帳の中で";
    classkey   = "InTheNight";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path       = PATH_THEHUNT;

    
}

// 重畳数に応じたブースト値（1〜5段階）






void InTheNight::onEquip(BattleContext& ctx, CharacterID characterId){
    Character* character = ctx.getCharacterBylightcone(*this);
    character->status.CritRate += mTable.getCritRateBoostTables();
}

void InTheNight::onBasicAttack(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId){
    Character* character = ctx.getCharacterBylightcone(*this);
    printf("[%s]バフ前通常与ダメージ %.2f\n", character->status.name.c_str(),character->status.Basic_DMG_Boost);

    if(mTable.getCurrentStacks() > 0){
        character->status.Basic_DMG_Boost -= mTable.getBasicAttackBoost() * mTable.getCurrentStacks();
        character->status.Skill_DMG_Boost -= mTable.getSkillAttackBoost() * mTable.getCurrentStacks();
        mTable.getCurrentStacks() = 0;
    }

    if(character->status.Spd >= 100){
       int newStacks = (character->status.Spd - 100) / 10;

       if(newStacks > 6){
        newStacks = 6;
       }

       if(newStacks > 0){
        character->status.Basic_DMG_Boost += mTable.getBasicAttackBoost() * newStacks;
        character->status.Skill_DMG_Boost += mTable.getSkillAttackBoost() * newStacks;
        mTable.getCurrentStacks() = newStacks;
       }
    }
    printf("[%s]バフ後通常与ダメージ %.2f\n", character->status.name.c_str(),character->status.Basic_DMG_Boost);
    
}

void InTheNight::onSkill(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId) {
    Character* character = ctx.getCharacterBylightcone(*this);
     printf("[%s]バフ前スキル与ダメージ %.2f", character->status.name.c_str(),character->status.Skill_DMG_Boost);
    if(mTable.getCurrentStacks() > 0){
        character->status.Basic_DMG_Boost -= mTable.getBasicAttackBoost() * mTable.getCurrentStacks();
        character->status.Skill_DMG_Boost -= mTable.getSkillAttackBoost() * mTable.getCurrentStacks();
        mTable.getCurrentStacks() = 0;
    }

    if(character->status.Spd >= 100){
       int newStacks = (character->status.Spd - 100) / 10;

       if(newStacks > 6){
        newStacks = 6;
       }

       if(newStacks > 0){
        character->status.Basic_DMG_Boost += mTable.getBasicAttackBoost() * newStacks;
        character->status.Skill_DMG_Boost += mTable.getSkillAttackBoost() * newStacks;
        mTable.getCurrentStacks() = newStacks;
       }
    printf("[%s]バフ後スキル与ダメージ %.2f", character->status.name.c_str(),character->status.Skill_DMG_Boost);
    }
}


void InTheNight::onUltimate(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId) {
    Character* character = ctx.getCharacterBylightcone(*this);
    printf("[%s]バフ前会心ダメージ %.2f", character->status.name.c_str(),character->status.CritDmg);
    if(character->status.Spd >= 100){
       int newStacks = (character->status.Spd - 100) / 10;

       if(newStacks > 6){
        newStacks = 6;
       }

       if(newStacks > 0){
        character->status.CritDmg += mTable.getUltCritDmgBoost() * newStacks;
        mTable.getCurrentStacks() = newStacks;
       }
    }
    printf("[%s]バフ後会心ダメージ %.2f", character->status.name.c_str(),character->status.CritDmg);
    
}

void InTheNight::onUltimateEnd(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId){
    Character* character = ctx.getCharacterBylightcone(*this);
    if(mTable.getCurrentStacks() > 0){
        character->status.CritDmg -= mTable.getUltCritDmgBoost() * mTable.getCurrentStacks();
        mTable.getCurrentStacks() = 0;  
    }
}

