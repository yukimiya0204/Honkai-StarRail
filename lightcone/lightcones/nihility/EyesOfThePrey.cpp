#include "EyesOfThePrey.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"

EyesOfThePrey::EyesOfThePrey(int rank)
{
    id = lightcone_ID_Eyes_Of_The_Prey;
    name = "Eyes of the Prey";
    classkey = "EyesOfThePrey";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_NIHILITY;
}





void EyesOfThePrey::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry effectHitBuff = {};
    effectHitBuff.sourceId = character->id;
    effectHitBuff.uniqueId = -1;
    effectHitBuff.either = BUFF;
    effectHitBuff.buffId = BUFFID_EYES_OF_THE_PREY_EFFECT_HIT_UP;
    effectHitBuff.type = BUFF_EFFECT_HIT_UP;
    effectHitBuff.isChar = true;
    effectHitBuff.value = mTable.getEffectHitBoostTables();
    effectHitBuff.duration = -1;
    effectHitBuff.stack = -1;
    effectHitBuff.ableCount = -1;
    effectHitBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(effectHitBuff);

    BuffEntry dotDmgBuff = effectHitBuff;
    dotDmgBuff.buffId = BUFFID_EYES_OF_THE_PREY_DOT_DMG_UP;
    dotDmgBuff.type = BUFF_DOT_DMG_UP;
    dotDmgBuff.value = mTable.getDotDmgBoostTables();
    character->addBuff(dotDmgBuff);
}

