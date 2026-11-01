#include "ItsShowtime.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

ItsShowtime::ItsShowtime(int rank)
{
    id = lightcone_ID_Its_Showtime;
    name = "It's Showtime";
    classkey = "ItsShowtime";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_NIHILITY;

}





void ItsShowtime::onBattleStart(BattleContext& ctx , CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(character->status.EffectHit >= threshold)
    {
        BuffEntry buff = {};
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_ITS_SHOWTIME_ATK_UP;
        buff.type = BUFF_ATK_UP;
        buff.isChar = true;
        buff.value = mTable.getAtkBoostTables();
        buff.duration = -1;
        buff.stack = 1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        character->removeBuffByBuffId(BUFFID_ITS_SHOWTIME_ATK_UP);
        character->addBuff(buff);
    }
}

void ItsShowtime::onTurnStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(character->status.EffectHit >= threshold)
    {
        if(!character->isBuffIdActive(BUFFID_ITS_SHOWTIME_ATK_UP))
        {
            BuffEntry buff = {};
            buff.sourceId = character->id;
            buff.uniqueId = -1;
            buff.either = BUFF;
            buff.buffId = BUFFID_ITS_SHOWTIME_ATK_UP;
            buff.type = BUFF_ATK_UP;
            buff.isChar = true;
            buff.value = mTable.getAtkBoostTables();
            buff.duration = -1;
            buff.stack = 1;
            buff.ableCount = -1;
            buff.durationType = DURATION_TYPE_FOREVER;
            character->addBuff(buff);
        }
    }
    else
    {
        if(character->isBuffIdActive(BUFFID_ITS_SHOWTIME_ATK_UP))
        {
            character->removeBuffByBuffId(BUFFID_ITS_SHOWTIME_ATK_UP);
        }
    }
}

void ItsShowtime::onDebuffApplied(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(character->isBuffIdActive(BUFFID_ITS_SHOWTIME_DMG_ALL_UP))
    {
        BuffEntry* buff = character->getCharacterBuff(BUFFID_ITS_SHOWTIME_DMG_ALL_UP);
        character->removeBuffEffect(*buff);
        buff->stack++;
        if(buff->stack >= maxStack) buff->stack = maxStack;
        buff->value = mTable.getDmgBoostTables() * buff->stack;
        character->applyBuffEffect(*buff);
        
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
        buff.value = mTable.getDmgBoostTables();
        buff.duration = 1;
        buff.stack = 1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_TURN;
        character->addBuff(buff);
    }
}