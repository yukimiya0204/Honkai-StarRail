#include "EyesOfThePrey.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"

EyesOfThePrey::EyesOfThePrey(int rank)
{
    id = LIGHTCONE_ID_Eyes_Of_The_Prey;
    name = "Eyes of the Prey";
    classkey = "EyesOfThePrey";
    this->rank = rank;
    path = PATH_NIHILITY;
}

float EyesOfThePrey::getEffectHitBoost() const
{
    const float table[] = {0.20f, 0.25f, 0.30f, 0.35f, 0.40f};
    return table[rank - 1];
}

float EyesOfThePrey::getDotDmgBoost() const
{
    const float table[] = {0.24f, 0.30f, 0.36f, 0.42f, 0.48f};
    return table[rank - 1];
}

void EyesOfThePrey::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry effectHitBuff = {};
    effectHitBuff.sourceId = character->id;
    effectHitBuff.uniqueId = -1;
    effectHitBuff.either = BUFF;
    effectHitBuff.buffId = BUFFID_EYES_OF_THE_PREY_EFFECT_HIT_UP;
    effectHitBuff.type = BUFF_EFFECT_HIT_UP;
    effectHitBuff.isChar = true;
    effectHitBuff.value = getEffectHitBoost();
    effectHitBuff.duration = -1;
    effectHitBuff.stack = -1;
    effectHitBuff.ableCount = -1;
    effectHitBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(effectHitBuff);

    BuffEntry dotDmgBuff = effectHitBuff;
    dotDmgBuff.buffId = BUFFID_EYES_OF_THE_PREY_DOT_DMG_UP;
    dotDmgBuff.type = BUFF_DOT_DMG_UP;
    dotDmgBuff.value = getDotDmgBoost();
    character->addBuff(dotDmgBuff);
}

