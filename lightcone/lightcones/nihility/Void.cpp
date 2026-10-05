#include "Void.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

Void::Void(int rank)
{
    id = LIGHTCONE_ID_Void;
    name = "Void";
    classkey = "Void";
    this->rank = rank;
    path = PATH_NIHILITY;
}

float Void::getEffectHitRate() const
{
    const float table[] = {0.20f, 0.25f, 0.30f, 0.35f, 0.40f};
    return table[rank - 1];
}

void Void::onBattleStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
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
    buff.value = getEffectHitRate();
    buff.duration = 3;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;

    character->addBuff(buff);
}

