#include "SubscribeForMore.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

SubscribeForMore::SubscribeForMore(int rank)
{
    id = lightcone_ID_Subscribe_For_More;
    name = "Subscribe for More!";
    classkey = "SubscribeForMore";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_THEHUNT;
}



void SubscribeForMore::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry basicBuff = {};
    basicBuff.sourceId = character->id;
    basicBuff.uniqueId = -1;
    basicBuff.either = BUFF;
    basicBuff.buffId = BUFFID_SUBSCRIBE_FOR_MORE_BASIC_DMG_UP;
    basicBuff.type = BUFF_BASIC_DMG_UP;
    basicBuff.isChar = true;
    basicBuff.value = mTable.getDmgBoostTables();
    basicBuff.duration = -1;
    basicBuff.stack = -1;
    basicBuff.ableCount = -1;
    basicBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(basicBuff);

    BuffEntry skillBuff = basicBuff;
    skillBuff.buffId = BUFFID_SUBSCRIBE_FOR_MORE_SKILL_DMG_UP;
    skillBuff.type = BUFF_SKILL_DMG_UP;
    character->addBuff(skillBuff);
}

void SubscribeForMore::onTurnStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(character->canUseUltimate() && !isActivated)
    {
        BuffEntry basicBuff = {};
        basicBuff.sourceId = character->id;
        basicBuff.uniqueId = -1;
        basicBuff.either = BUFF;
        basicBuff.buffId = BUFFID_SUBSCRIBE_FOR_MORE_AND_MORE_BASIC_DMG_UP;
        basicBuff.type = BUFF_BASIC_DMG_UP;
        basicBuff.isChar = true;
        basicBuff.value = mTable.getDmgBoostTables();
        basicBuff.duration = -1;
        basicBuff.stack = -1;
        basicBuff.ableCount = -1;
        basicBuff.durationType = DURATION_TYPE_FOREVER;
        character->removeBuffByBuffId(BUFFID_SUBSCRIBE_FOR_MORE_AND_MORE_BASIC_DMG_UP);
        character->addBuff(basicBuff);

        BuffEntry skillBuff = basicBuff;
        skillBuff.buffId = BUFFID_SUBSCRIBE_FOR_MORE_AND_MORE_SKILL_DMG_UP;
        skillBuff.type = BUFF_SKILL_DMG_UP;
        character->removeBuffByBuffId(BUFFID_SUBSCRIBE_FOR_MORE_AND_MORE_SKILL_DMG_UP);
        character->addBuff(skillBuff);
        isActivated = true;
    }
    else if(isActivated)
    {
        character->removeBuffByBuffId(BUFFID_SUBSCRIBE_FOR_MORE_AND_MORE_BASIC_DMG_UP);
        character->removeBuffByBuffId(BUFFID_SUBSCRIBE_FOR_MORE_AND_MORE_SKILL_DMG_UP);
        isActivated = false;
    }
}