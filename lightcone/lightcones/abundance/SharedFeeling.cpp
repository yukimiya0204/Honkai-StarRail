#include "SharedFeeling.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

SharedFeeling::SharedFeeling(int rank)
{
    id = LIGHTCONE_ID_Shared_Feeling;
    name = "Shared Feeling";
    classkey = "SharedFeeling";
    this->rank = rank;
    path = PATH_ABUNDANCE;
}

float SharedFeeling::getHealingBoost() const
{
    const float table[] = {0.10f, 0.125f, 0.15f, 0.175f, 0.20f};
    return table[rank - 1];
}

float SharedFeeling::getEP() const
{
    const float table[] = {2.0f, 2.5f, 3.0f, 3.5f, 4.0f};
    return table[rank - 1];
}

void SharedFeeling::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry healingBoostBuff;
    healingBoostBuff.sourceId = character->id;
    healingBoostBuff.uniqueId = -1;
    healingBoostBuff.either = BUFF;
    healingBoostBuff.buffId = BUFFID_SHARED_FEELING_HEALING_RATE_UP;
    healingBoostBuff.type = BUFF_HEALING_RATE_UP;
    healingBoostBuff.isOwnBuff = false;
    healingBoostBuff.isChar = true;
    healingBoostBuff.isSkill = true;
    healingBoostBuff.isDoT = false;
    healingBoostBuff.value = getHealingBoost();
    healingBoostBuff.duration = -1;
    healingBoostBuff.stack = -1;
    healingBoostBuff.ableCount = -1;
    healingBoostBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(healingBoostBuff);

    BuffEntry epBuff;
    epBuff.sourceId = character->id;
    epBuff.uniqueId = -1;
    epBuff.either = BUFF;
    epBuff.buffId = BUFFID_SHARED_FEELING_EP_UP;
    epBuff.type = BUFF_DEBUFF_MAX;
    epBuff.isOwnBuff = false;
    epBuff.isChar = true;
    epBuff.isSkill = true;
    epBuff.isDoT = false;
    epBuff.value = getEP();
    epBuff.duration = -1;
    epBuff.stack = -1;
    epBuff.ableCount = -1;
    epBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(epBuff);
}

void SharedFeeling::onWarmerSkill(BattleContext& ctx, std::vector<Enemy*>&, int select)
{
    for (Character* member : ctx.getParty()) {
        member->gainEP(getEP());
    }
}