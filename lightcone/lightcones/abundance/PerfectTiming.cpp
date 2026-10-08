#include "PerfectTiming.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
PerfectTiming::PerfectTiming(int rank)
{
    id = LIGHTCONE_ID_Perfect_Timing;
    name = "Perfect Timing";
    classkey = "PerfectTiming";
    this->rank = rank;
    path = PATH_ABUNDANCE;
}

float PerfectTiming::getEffectRes() const {
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

float PerfectTiming::getHealingBoost() const {
    const float table[] = {0.33f, 0.36f, 0.39f, 0.42f, 0.45f};
    return table[rank - 1];
}

float PerfectTiming::getLimit() const {
    const float table[] = {0.15f, 0.18f, 0.21f, 0.24f, 0.27f};
    return table[rank - 1];
}

float PerfectTiming::calcHealingBoost(BattleContext& ctx) const 
{
    Character* character = ctx.getCharacterByLightCone(*this);
    float healingBoost = character->status.EffectRes * getHealingBoost();
    if(healingBoost > getLimit()) healingBoost = getLimit();
    return healingBoost;
} 

void PerfectTiming::onEquip(BattleContext& ctx) 
{
    Character* character = ctx.getCharacterByLightCone(*this);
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
    effectResBuff.value = getEffectRes(); 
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