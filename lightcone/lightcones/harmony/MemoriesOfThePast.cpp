#include "MemoriesOfThePast.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

MemoriesOfThePast::MemoriesOfThePast(int rank)
{
    id = LIGHTCONE_ID_Memories_Of_The_Past;
    name = "Memories of the Past";
    classkey = "MemoriesOfThePast";
    this->rank = rank;
    path = PATH_HARMONY;
}

float MemoriesOfThePast::getBreakEffect() const
{
    const float table[] = {0.28f, 0.35f, 0.42f, 0.49f, 0.56f};
    return table[rank - 1];
}

float MemoriesOfThePast::getEP() const
{
    const float table[] = {4.0f, 5.0f, 6.0f, 7.0f, 8.0f};
    return table[rank - 1];
}

void MemoriesOfThePast::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_MEMORIES_OF_THE_PAST_BREAK_EFFECT_UP;
    buff.type = BUFF_BREAK_EFFECT_UP;
    buff.isChar = true;
    buff.value = getBreakEffect();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);

    BuffEntry epBuff = buff;
    epBuff.buffId = BUFFID_MEMORIES_OF_THE_PAST_EP_UP;
    epBuff.type = BUFF_DEBUFF_MAX;
    epBuff.value = getEP();
    character->addBuff(epBuff);
}

void MemoriesOfThePast::onWarmerAttackEnd(BattleContext& ctx , std::vector<Enemy*>&)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if (!available) return;
    available = false;
    character->gainEP(getEP());
}

void MemoriesOfThePast::onMyTurnStart(BattleContext&)
{
    available = true;
}