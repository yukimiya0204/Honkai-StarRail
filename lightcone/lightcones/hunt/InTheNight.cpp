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

void InTheNight::applyCritRateBuff(BattleContext& ctx){
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_INTHENIGHT_CRIT_RATE_UP;
    buff.type = BUFF_CRIT_RATE_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = false;
    buff.isDoT = false;
    buff.value = mTable.getCritRateBoostTables(); 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    character->addBuff(buff);
}

void InTheNight::applyDmgBoostBuff(BattleContext& ctx, Character& character, int newStacks){
    BuffEntry buff = {};
    buff.sourceId = character.id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_INTHENIGHT_BASIC_DMG_UP;
    buff.type = BUFF_BASIC_DMG_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = false;
    buff.isDoT = false;
    buff.value = mTable.getDmgBoostTables() * buff.stack; 
    buff.duration = -1; 
    buff.stack = newStacks; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    character.addBuff(buff);

    BuffEntry buff2 = buff;
    buff2.buffId = BUFFID_INTHENIGHT_SKILL_DMG_UP;
    character.addBuff(buff2);
    currentStacks = newStacks;
    isBuffActive = true;
}

void InTheNight::applyDmgBoostIfDiffStacks(BattleContext& ctx, Character& character, int newStacks){
    if(isDiffStacks(newStacks)){
        BuffEntry* basicBuff = character.getCharacterBuff(BUFFID_INTHENIGHT_BASIC_DMG_UP);
        BuffEntry* skillBuff = character.getCharacterBuff(BUFFID_INTHENIGHT_SKILL_DMG_UP);
            
        character.removeBuffEffect(*basicBuff);
        character.removeBuffEffect(*skillBuff);

        basicBuff->stack = newStacks;
        basicBuff->value = mTable.getDmgBoostTables() * basicBuff->stack;
        skillBuff->stack = newStacks;
        skillBuff->value = mTable.getDmgBoostTables() * skillBuff->stack;

        character.applyBuffEffect(*basicBuff);
        character.applyBuffEffect(*skillBuff);
    }
}

void InTheNight::applyDmgBoost(BattleContext& ctx){
    Character* character = ctx.getCharacterBylightcone(*this);
    if(!isOverThreshold(*character))  { isBuffActive = false; return; }
    int newStacks = calcStacks(*character);
    if(!character->isBuffIdActive(BUFFID_INTHENIGHT_BASIC_DMG_UP))
    {
        applyDmgBoostBuff(ctx, *character, newStacks);
    }
    else
    {   
        applyDmgBoostIfDiffStacks(ctx, *character, newStacks);
    }
}

bool InTheNight::isOverThreshold(Character& character){
    if(character.status.Spd > mTable.getThreshold()){
        return true;
    }
    else if(character.isBuffIdActive(BUFFID_INTHENIGHT_BASIC_DMG_UP))
    {
        character.removeBuffByBuffId(BUFFID_INTHENIGHT_BASIC_DMG_UP);
        character.removeBuffByBuffId(BUFFID_INTHENIGHT_SKILL_DMG_UP);
    }
    return false;
}

bool InTheNight::isDiffStacks(int newStacks){
    if(newStacks != currentStacks){
        return true;
    }
    return false;
}

int InTheNight::calcStacks(Character& character){
    int stacks = (character.status.Spd - mTable.getThreshold()) / mTable.getSpeed();
    clampStacks(stacks);
    return stacks;
}

void InTheNight::clampStacks(int& stacks){
    if(stacks > mTable.getMaxStacks()){
        stacks = mTable.getMaxStacks();
    }
}


void InTheNight::onEquip(BattleContext& ctx, CharacterID characterId){
    applyCritRateBuff(ctx);
}

void InTheNight::onTurnStart(BattleContext& ctx, CharacterID characterId){
    applyDmgBoost(ctx);
}

void InTheNight::applyUltCritDmgBoost(BattleContext& ctx, Character& character){
    if(isBuffActive){
        character.status.CritDmg += mTable.getUltCritDmgBoostTables() * currentStacks;
    }
}

void InTheNight::removeUltCritDmgBoost(BattleContext& ctx, Character& character){
    if(isBuffActive){
        character.status.CritDmg -= mTable.getUltCritDmgBoostTables() * currentStacks;
    }
}


void InTheNight::onUltimate(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId) {
    Character* character = ctx.getCharacterBylightcone(*this);
    printf("[%s]バフ前会心ダメージ %.2f", character->status.name.c_str(),character->status.CritDmg);
    applyUltCritDmgBoost(ctx, *character);
    printf("[%s]バフ後会心ダメージ %.2f", character->status.name.c_str(),character->status.CritDmg);
    
}

void InTheNight::onUltimateEnd(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId){
    Character* character = ctx.getCharacterBylightcone(*this);
    removeUltCritDmgBoost(ctx, *character);
}

