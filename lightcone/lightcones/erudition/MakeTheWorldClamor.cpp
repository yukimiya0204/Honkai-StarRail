#include "MakeTheWorldClamor.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

MakeTheWorldClamor::MakeTheWorldClamor(int rank)
{
    id = lightcone_ID_Make_The_World_Clamor;
    name = "Make the World Clamor";
    classkey = "MakeTheWorldClamor";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ERUDITION;
}





void MakeTheWorldClamor::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_MAKE_THE_WORLD_CLAMOR_ULT_DMG_UP;
    buff.type = BUFF_ULT_DMG_UP;
    buff.isChar = true;
    buff.value = mTable.getUltDmgBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void MakeTheWorldClamor::onBattleStart(BattleContext& ctx , CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    character->gainEP(mTable.getEPTables());
}