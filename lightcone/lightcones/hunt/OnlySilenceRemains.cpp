#include "OnlySilenceRemains.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

OnlySilenceRemains::OnlySilenceRemains(int rank)
{
    id = lightcone_ID_Only_Silence_Remains;
    name = "Only Silence Remains";
    classkey = "OnlySilenceRemains";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_THEHUNT;
}





void OnlySilenceRemains::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_ONLY_SILENCE_REMAINS_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = mTable.getAtkBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void OnlySilenceRemains::applyCritRateBuff(BattleContext& ctx)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(isActivated) return;

    isActivated = true;
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_ONLY_SILENCE_REMAINS_CRIT_RATE_UP;
    buff.type = BUFF_CRIT_RATE_UP;
    buff.isChar = true;
    buff.value = mTable.getCritRateBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void OnlySilenceRemains::checkCritRateBuff(BattleContext& ctx)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if (ctx.getEnemies().size() > 2) 
    {
        if(!isActivated) return;
        isActivated = false; 
        BuffEntry* buff = character->getCharacterBuff(BUFFID_ONLY_SILENCE_REMAINS_CRIT_RATE_UP);
        if(buff == nullptr)
        {
            printf("[OnlySilenceRemains::checkCritRateBuff] Buff not found.\n");
            return;
        }
        character->removeBuffEffect(*buff);
        character->removeBuffByBuffId(BUFFID_ONLY_SILENCE_REMAINS_CRIT_RATE_UP);
        
    }
    else
    {
        applyCritRateBuff(ctx);
    }
    
}

void OnlySilenceRemains::onTurnStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    checkCritRateBuff(ctx);
}

void OnlySilenceRemains::onBattleStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    checkCritRateBuff(ctx);
}
