#include "AfterTheCharmonyFall.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

AfterTheCharmonyFall::AfterTheCharmonyFall(int rank)
{
    id = LIGHTCONE_ID_After_The_Charmony_Fall;
    name = "After the Charmony Fall";
    classkey = "AfterTheCharmonyFall";
    this->rank = rank;
    path = PATH_ERUDITION;
}

float AfterTheCharmonyFall::getBreakEffect() const
{
    const float table[] = {0.28f, 0.35f, 0.42f, 0.49f, 0.56f};
    return table[rank - 1];
}

float AfterTheCharmonyFall::getSpdBoost() const
{
    const float table[] = {0.08f, 0.10f, 0.12f, 0.14f, 0.16f};
    return table[rank - 1];
}

void AfterTheCharmonyFall::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_AFTER_THE_CHARMONY_FALL_BREAK_EFFECT_UP;
    buff.type = BUFF_BREAK_EFFECT_UP;
    buff.isChar = true;
    buff.value = getBreakEffect();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void AfterTheCharmonyFall::onWarmerUltimateEnd(BattleContext& ctx , std::vector<Enemy*>&)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_AFTER_THE_CHARMONY_FALL_SPD_UP;
    buff.type = BUFF_SPD_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.value = getSpdBoost();
    buff.duration = 2;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    character->removeBuffByBuffId(BUFFID_AFTER_THE_CHARMONY_FALL_SPD_UP);
    character->addBuff(buff);
}