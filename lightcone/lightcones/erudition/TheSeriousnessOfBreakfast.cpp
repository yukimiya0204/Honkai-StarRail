#include "TheSeriousnessOfBreakfast.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

TheSeriousnessOfBreakfast::TheSeriousnessOfBreakfast(int rank)
{
    id = LIGHTCONE_ID_The_Seriousness_Of_Breakfast;
    name = "The Seriousness of Breakfast";
    classkey = "TheSeriousnessOfBreakfast";
    this->rank = rank;
    path = PATH_ERUDITION;
}

float TheSeriousnessOfBreakfast::getDmgBoost() const
{
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

float TheSeriousnessOfBreakfast::getAtkBoost() const
{
    const float table[] = {0.04f, 0.05f, 0.06f, 0.07f, 0.08f};
    return table[rank - 1];
}

void TheSeriousnessOfBreakfast::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_THE_SERIOUSNESS_OF_BREAKFAST_DMG_UP;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isChar = true;
    buff.value = getDmgBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void TheSeriousnessOfBreakfast::onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if (stackCount >= 3) return;
    stackCount++;

    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_THE_SERIOUSNESS_OF_BREAKFAST_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = getAtkBoost() * stackCount;
    buff.duration = -1;
    buff.stack = stackCount;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}