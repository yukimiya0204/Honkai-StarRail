#include "AfterTheCharmonyFall.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

AfterTheCharmonyFall::AfterTheCharmonyFall(int rank)
{
    id = lightcone_ID_After_The_Charmony_Fall;
    name = "After the Charmony Fall";
    classkey = "AfterTheCharmonyFall";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ERUDITION;
}





void AfterTheCharmonyFall::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_AFTER_THE_CHARMONY_FALL_BREAK_EFFECT_UP;
    buff.type = BUFF_BREAK_EFFECT_UP;
    buff.isChar = true;
    buff.value = mTable.getBreakEffectTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void AfterTheCharmonyFall::onWarmerUltimateEnd(BattleContext& ctx , std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_AFTER_THE_CHARMONY_FALL_SPD_UP;
    buff.type = BUFF_SPD_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.value = mTable.getSpdBoostTables();
    buff.duration = 2;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    character->removeBuffByBuffId(BUFFID_AFTER_THE_CHARMONY_FALL_SPD_UP);
    character->addBuff(buff);
}