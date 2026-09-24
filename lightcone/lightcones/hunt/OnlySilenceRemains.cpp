#include "OnlySilenceRemains.h"
#include "../../../character/Character.h"
#include "../../../battle/BattleContext.h"

OnlySilenceRemains::OnlySilenceRemains(int rank)
{
    id = LIGHTCONE_ID_Only_Silence_Remains;
    name = "Only Silence Remains";
    classkey = "OnlySilenceRemains";
    this->rank = rank;
    path = PATH_THEHUNT;
}

float OnlySilenceRemains::getAtkBoost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

float OnlySilenceRemains::getCritRateBoost() const
{
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

void OnlySilenceRemains::onEquip(Character* character)
{
    BuffEntry buff = {};
    buff.sourceId = id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_ONLY_SILENCE_REMAINS_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = getAtkBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void OnlySilenceRemains::applyCritRateBuff(Character* character, BattleContext& ctx)
{
    if(isActivated) return;

    isActivated = true;
    BuffEntry buff = {};
    buff.sourceId = id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_ONLY_SILENCE_REMAINS_CRIT_RATE_UP;
    buff.type = BUFF_CRIT_RATE_UP;
    buff.isChar = true;
    buff.value = getCritRateBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void OnlySilenceRemains::checkCritRateBuff(Character* character, BattleContext& ctx)
{
    if (ctx.getEnemies().size() > 2) 
    {
        if(!isActivated) return;
        isActivated = false; 
        BuffEntry& buff = character->getBuff(BUFFID_ONLY_SILENCE_REMAINS_CRIT_RATE_UP);
        character->removeBuffEffect(buff);
        character->removeBuffByBuffId(BUFFID_ONLY_SILENCE_REMAINS_CRIT_RATE_UP);
        
    }
    else
    {
        applyCritRateBuff(character, ctx);
    }
    
}

void OnlySilenceRemains::onTurnStart(Character* character, BattleContext& ctx)
{
    checkCritRateBuff(character, ctx);
}

void OnlySilenceRemains::onBattleStart(Character* character, BattleContext& ctx)
{
    checkCritRateBuff(character, ctx);
}
