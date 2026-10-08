#include "IndeliblePromise.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

IndeliblePromise::IndeliblePromise(int rank)
{
    id = LIGHTCONE_ID_Indelible_Promise;
    name = "Indelible Promise";
    classkey = "IndeliblePromise";
    this->rank = rank;
    path = PATH_DESTRUCTION;
}

float IndeliblePromise::getBreakEffect() const
{
    const float table[] = {0.28f, 0.35f, 0.42f, 0.49f, 0.56f};
    return table[rank - 1];
}

float IndeliblePromise::getCritRateBoost() const
{
    const float table[] = {0.15f, 0.1875f, 0.225f, 0.2625f, 0.30f};
    return table[rank - 1];
}

void IndeliblePromise::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_INDELIBLE_PROMISE_BREAK_EFFECT_UP;
    buff.type = BUFF_BREAK_EFFECT_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = getBreakEffect();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void IndeliblePromise::onWarmerUltimate(BattleContext& ctx , std::vector<Enemy*>&)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_INDELIBLE_PROMISE_CRIT_RATE_UP;
    buff.type = BUFF_CRIT_RATE_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = getCritRateBoost();
    buff.duration = 2;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    character->removeBuffByBuffId(BUFFID_INDELIBLE_PROMISE_CRIT_RATE_UP);
    character->addBuff(buff);
}