#include "IndeliblePromise.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

IndeliblePromise::IndeliblePromise(int rank)
{
    id = lightcone_ID_Indelible_Promise;
    name = "Indelible Promise";
    classkey = "IndeliblePromise";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_DESTRUCTION;
}





void IndeliblePromise::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
    buff.value = mTable.getBreakEffectTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void IndeliblePromise::onWarmerUltimate(BattleContext& ctx , std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
    buff.value = mTable.getCritRateBoostTables();
    buff.duration = 2;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    character->removeBuffByBuffId(BUFFID_INDELIBLE_PROMISE_CRIT_RATE_UP);
    character->addBuff(buff);
}