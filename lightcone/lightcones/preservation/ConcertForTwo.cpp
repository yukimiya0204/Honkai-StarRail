#include "ConcertForTwo.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

ConcertForTwo::ConcertForTwo(int rank)
{
    id = lightcone_ID_Concert_For_Two;
    name = "Concert for Two";
    classkey = "ConcertForTwo";
    this->rank = rank;
    path = PATH_PRESERVATION;
    mTable.Inititalize(&this->rank);
}



void ConcertForTwo::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_CONCERT_FOR_TWO_DEF_UP;
    buff.type = BUFF_DEF_UP;
    buff.isChar = true;
    buff.value = mTable.getDefBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->removeBuffByBuffId(BUFFID_CONCERT_FOR_TWO_DEF_UP);
    character->addBuff(buff);
}

void ConcertForTwo::onTurnStart(BattleContext& ctx, CharacterID characterId) 
{
    Character* character = ctx.getCharacterBylightcone(*this);
    std::vector<Character*>& party = ctx.getParty();
    mTable.getCount() = 0;
    
    for (Character* ally : party) 
    {
        if(ally->status.shield > 0)
        {
            mTable.getCount()++;
        }
    }

    if(character->isBuffIdActive(BUFFID_CONCERT_FOR_TWO_DMG_ALL_UP))
    {
        BuffEntry* buff = character->getCharacterBuff(BUFFID_CONCERT_FOR_TWO_DMG_ALL_UP);
        character->removeBuffEffect(*buff);
        buff->stack = mTable.getCount();
        buff->value = mTable.getDmgBoostTables() * mTable.getCount();
        character->applyBuffEffect(*buff);
    }
    else
    {
        BuffEntry buff = {};
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_CONCERT_FOR_TWO_DMG_ALL_UP;
        buff.type = BUFF_ALL_DMG_UP;
        buff.isChar = true;
        buff.value = mTable.getDmgBoostTables() * mTable.getCount();
        buff.duration = -1;
        buff.stack = mTable.getCount();
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        character->addBuff(buff);
    }
}