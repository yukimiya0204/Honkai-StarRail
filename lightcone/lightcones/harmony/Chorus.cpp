#include "Chorus.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

Chorus::Chorus(int rank)
{
    id = LIGHTCONE_ID_Chorus;
    name = "合唱";
    classkey = "Chorus";
    this->rank = rank;
    path = PATH_HARMONY;
}

float Chorus::getAttackBoost() const
{
    const float table[] = {0.08f, 0.09f, 0.10f, 0.11f, 0.12f};
    return table[rank - 1];
}

void Chorus::onBattleStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
        BuffEntry buff;
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_CHORUS_ATK_UP;
        buff.type = BUFF_ATK_UP;
        buff.isOwnBuff = false;
        buff.isChar = true;
        buff.isSkill = false;
        buff.isDoT = false;
        buff.value = getAttackBoost();
        buff.duration = -1;
        buff.stack = -1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        
        character->addBuff(buff);
}