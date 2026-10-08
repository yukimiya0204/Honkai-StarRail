#include "SubscribeForMore.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

SubscribeForMore::SubscribeForMore(int rank)
{
    id = LIGHTCONE_ID_Subscribe_For_More;
    name = "Subscribe for More!";
    classkey = "SubscribeForMore";
    this->rank = rank;
    path = PATH_THEHUNT;
}

float SubscribeForMore::getDmgBoost() const
{
    const float table[] = {0.24f, 0.30f, 0.36f, 0.42f, 0.48f};
    return table[rank - 1];
}

void SubscribeForMore::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry basicBuff = {};
    basicBuff.sourceId = character->id;
    basicBuff.uniqueId = -1;
    basicBuff.either = BUFF;
    basicBuff.buffId = BUFFID_SUBSCRIBE_FOR_MORE_BASIC_DMG_UP;
    basicBuff.type = BUFF_BASIC_DMG_UP;
    basicBuff.isChar = true;
    basicBuff.value = getDmgBoost();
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

void SubscribeForMore::onTurnStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(character->canUseUltimate() && !isActivated)
    {
        BuffEntry basicBuff = {};
        basicBuff.sourceId = character->id;
        basicBuff.uniqueId = -1;
        basicBuff.either = BUFF;
        basicBuff.buffId = BUFFID_SUBSCRIBE_FOR_MORE_AND_MORE_BASIC_DMG_UP;
        basicBuff.type = BUFF_BASIC_DMG_UP;
        basicBuff.isChar = true;
        basicBuff.value = getDmgBoost();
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