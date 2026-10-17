#include "PerfectTiming.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
PerfectTiming::PerfectTiming(int rank)
{
    id = lightcone_ID_Perfect_Timing;
    name = "Perfect Timing";
    classkey = "PerfectTiming";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ABUNDANCE;
}







float PerfectTiming::calcHealingBoost(BattleContext& ctx) const 
{
    Character* character = ctx.getCharacterBylightcone(*this);
    float healingBoost = character->status.EffectRes * mTable.getHealingBoostTables();
    if(healingBoost > mTable.getLimitTables()) healingBoost = mTable.getLimitTables();
    return healingBoost;
} 

void PerfectTiming::onEquip(BattleContext& ctx, CharacterID characterId) 
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry effectResBuff;
    effectResBuff.sourceId = character->id;
    effectResBuff.uniqueId = -1; 
    effectResBuff.either = BUFF;
    effectResBuff.buffId = BUFFID_PERFECT_TIMING_EFFECT_RES_UP;
    effectResBuff.type = BUFF_EFFECT_RES_UP;
    effectResBuff.isOwnBuff = false;
    effectResBuff.isChar = true;
    effectResBuff.isSkill = true;
    effectResBuff.isDoT = false;
    effectResBuff.value = mTable.getEffectResTables(); 
    effectResBuff.duration = -1; 
    effectResBuff.stack = -1; 
    effectResBuff.durationType = DURATION_TYPE_FOREVER; 
    
    printf("[%s] 効果抵抗アップバフが適用されました。\n", name.c_str());

    character->addBuff(effectResBuff);

    BuffEntry healingBoostBuff;
    healingBoostBuff.sourceId = character->id;
    healingBoostBuff.uniqueId = -1; 
    healingBoostBuff.either = BUFF;
    healingBoostBuff.buffId = BUFFID_PERFECT_TIMING_HEALING_BOOST_UP;
    healingBoostBuff.type = BUFF_HEALING_RATE_UP;
    healingBoostBuff.isOwnBuff = false;
    healingBoostBuff.isChar = true;
    healingBoostBuff.isSkill = true;
    healingBoostBuff.isDoT = false;
    healingBoostBuff.value = calcHealingBoost(ctx); 
    healingBoostBuff.duration = -1; 
    healingBoostBuff.stack = -1; 
    healingBoostBuff.durationType = DURATION_TYPE_FOREVER; 
    
    printf("[%s] 回復効果アップバフが適用されました。\n", name.c_str());
    
    character->addBuff(healingBoostBuff);
}