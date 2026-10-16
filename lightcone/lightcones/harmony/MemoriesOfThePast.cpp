#include "MemoriesOfThePast.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

MemoriesOfThePast::MemoriesOfThePast(int rank)
{
    id = LIGHTCONE_ID_Memories_Of_The_Past;
    name = "Memories of the Past";
    classkey = "MemoriesOfThePast";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_HARMONY;
}





void MemoriesOfThePast::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_MEMORIES_OF_THE_PAST_BREAK_EFFECT_UP;
    buff.type = BUFF_BREAK_EFFECT_UP;
    buff.isChar = true;
    buff.value = mTable.getBreakEffectTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);

    BuffEntry epBuff = buff;
    epBuff.buffId = BUFFID_MEMORIES_OF_THE_PAST_EP_UP;
    epBuff.type = BUFF_DEBUFF_MAX;
    epBuff.value = mTable.getEPTables();
    character->addBuff(epBuff);
}

void MemoriesOfThePast::onWarmerAttackEnd(BattleContext& ctx , std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if (!available) return;
    available = false;
    character->gainEP(mTable.getEPTables());
}

void MemoriesOfThePast::onMyTurnStart(BattleContext&, CharacterID characterId)
{
    available = true;
}