#include "Void.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

Void::Void(int rank)
{
    id = lightcone_ID_Void;
    name = "Void";
    classkey = "Void";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_NIHILITY;
}



void Void::onBattleStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_VOID_EFFECT_HIT_UP;
    buff.type = BUFF_EFFECT_HIT_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = false;
    buff.isDoT = false;
    buff.value = mTable.getEffectHitRateTables();
    buff.duration = 3;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;

    character->addBuff(buff);
}

