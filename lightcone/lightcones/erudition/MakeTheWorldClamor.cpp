#include "MakeTheWorldClamor.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

MakeTheWorldClamor::MakeTheWorldClamor(int rank)
{
    id = LIGHTCONE_ID_Make_The_World_Clamor;
    name = "Make the World Clamor";
    classkey = "MakeTheWorldClamor";
    this->rank = rank;
    path = PATH_ERUDITION;
}

float MakeTheWorldClamor::getEP() const
{
    const float table[] = {20.0f, 23.0f, 26.0f, 29.0f, 32.0f};
    return table[rank - 1];
}

float MakeTheWorldClamor::getUltDmgBoost() const
{
    const float table[] = {0.32f, 0.40f, 0.48f, 0.56f, 0.64f};
    return table[rank - 1];
}

void MakeTheWorldClamor::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_MAKE_THE_WORLD_CLAMOR_ULT_DMG_UP;
    buff.type = BUFF_ULT_DMG_UP;
    buff.isChar = true;
    buff.value = getUltDmgBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void MakeTheWorldClamor::onBattleStart(BattleContext& ctx )
{
    Character* character = ctx.getCharacterByLightCone(*this);
    character->gainEP(getEP());
}