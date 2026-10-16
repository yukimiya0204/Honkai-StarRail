#include "TheSeriousnessOfBreakfast.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

TheSeriousnessOfBreakfast::TheSeriousnessOfBreakfast(int rank)
{
    id = LIGHTCONE_ID_The_Seriousness_Of_Breakfast;
    name = "The Seriousness of Breakfast";
    classkey = "TheSeriousnessOfBreakfast";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ERUDITION;
}





void TheSeriousnessOfBreakfast::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_THE_SERIOUSNESS_OF_BREAKFAST_DMG_UP;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isChar = true;
    buff.value = mTable.getDmgBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void TheSeriousnessOfBreakfast::onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if (mTable.getStackCount() >= 3) return;
    mTable.getStackCount()++;

    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_THE_SERIOUSNESS_OF_BREAKFAST_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = mTable.getAtkBoostTables() * mTable.getStackCount();
    buff.duration = -1;
    buff.stack = mTable.getStackCount();
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}