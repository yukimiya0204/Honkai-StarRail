#include "ItsShowtime.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

ItsShowtime::ItsShowtime(int rank)
{
    id = LIGHTCONE_ID_Its_Showtime;
    name = "It's Showtime";
    classkey = "ItsShowtime";
    this->rank = rank;
    path = PATH_NIHILITY;

}

float ItsShowtime::getAtkBoost() const
{
    const float table[] = {0.20f, 0.24f, 0.28f, 0.32f, 0.36f};
    return table[rank - 1];
}

float ItsShowtime::getDmgBoost() const
{
    const float table[] = {0.06f, 0.07f, 0.08f, 0.09f, 0.10f};
    return table[rank - 1];
}

void ItsShowtime::onBattleStart(BattleContext& ctx )
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(character->status.EffectHit >= threshold)
    {
        BuffEntry buff = {};
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_ITS_SHOWTIME_ATK_UP;
        buff.type = BUFF_ATK_UP;
        buff.isChar = true;
        buff.value = getAtkBoost();
        buff.duration = -1;
        buff.stack = 1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        character->removeBuffByBuffId(BUFFID_ITS_SHOWTIME_ATK_UP);
        character->addBuff(buff);
    }
}

void ItsShowtime::onTurnStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(character->status.EffectHit >= threshold)
    {
        if(!character->isBuffActive(BUFFID_ITS_SHOWTIME_ATK_UP))
        {
            BuffEntry buff = {};
            buff.sourceId = character->id;
            buff.uniqueId = -1;
            buff.either = BUFF;
            buff.buffId = BUFFID_ITS_SHOWTIME_ATK_UP;
            buff.type = BUFF_ATK_UP;
            buff.isChar = true;
            buff.value = getAtkBoost();
            buff.duration = -1;
            buff.stack = 1;
            buff.ableCount = -1;
            buff.durationType = DURATION_TYPE_FOREVER;
            character->addBuff(buff);
        }
    }
    else
    {
        if(character->isBuffActive(BUFFID_ITS_SHOWTIME_ATK_UP))
        {
            character->removeBuffByBuffId(BUFFID_ITS_SHOWTIME_ATK_UP);
        }
    }
}

void ItsShowtime::onDebuffApplied(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(character->isBuffActive(BUFFID_ITS_SHOWTIME_DMG_ALL_UP))
    {
        BuffEntry buff = character->getBuff(BUFFID_ITS_SHOWTIME_DMG_ALL_UP);
        character->removeBuffEffect(buff);
        buff.stack++;
        if(buff.stack >= maxStack) buff.stack = maxStack;
        buff.value = getDmgBoost() * buff.stack;
        character->applyBuffEffect(buff);
        
    }
    else
    {
        BuffEntry buff = {};
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_ITS_SHOWTIME_DMG_ALL_UP;
        buff.type = BUFF_ALL_DMG_UP;
        buff.isChar = true;
        buff.value = getDmgBoost();
        buff.duration = 1;
        buff.stack = 1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_TURN;
        character->addBuff(buff);
    }
}