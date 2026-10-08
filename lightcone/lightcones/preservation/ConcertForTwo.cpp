#include "ConcertForTwo.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

ConcertForTwo::ConcertForTwo(int rank)
{
    id = LIGHTCONE_ID_Concert_For_Two;
    name = "Concert for Two";
    classkey = "ConcertForTwo";
    this->rank = rank;
    path = PATH_PRESERVATION;
}

float ConcertForTwo::getDefBoost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

float ConcertForTwo::getDmgBoost() const
{
    const float table[] = {0.04f, 0.05f, 0.06f, 0.07f, 0.08f};
    return table[rank - 1];
}



void ConcertForTwo::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_CONCERT_FOR_TWO_DEF_UP;
    buff.type = BUFF_DEF_UP;
    buff.isChar = true;
    buff.value = getDefBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->removeBuffByBuffId(BUFFID_CONCERT_FOR_TWO_DEF_UP);
    character->addBuff(buff);
}

void ConcertForTwo::onTurnStart(BattleContext& ctx) 
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    count = 0;
    
    for (Character* ally : party) 
    {
        if(ally->status.Shield > 0)
        {
            count++;
        }
    }

    if(character->isBuffActive(BUFFID_CONCERT_FOR_TWO_DMG_ALL_UP))
    {
        BuffEntry& buff = character->getBuff(BUFFID_CONCERT_FOR_TWO_DMG_ALL_UP);
        character->removeBuffEffect(buff);
        buff.stack = count;
        buff.value = getDmgBoost() * count;
        character->applyBuffEffect(buff);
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
        buff.value = getDmgBoost() * count;
        buff.duration = -1;
        buff.stack = count;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        character->addBuff(buff);
    }
}