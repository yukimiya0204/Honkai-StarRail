#include "GeniusesRepose.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

GeniusesRepose::GeniusesRepose(int rank)
{
    id = LIGHTCONE_ID_Geniuses_Repose;
    name = "Geniuses' Repose";
    classkey = "GeniusesRepose";
    this->rank = rank;
    path = PATH_ERUDITION;
}

float GeniusesRepose::getAtkBoost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

float GeniusesRepose::getCritDmgBoost() const
{
    const float table[] = {0.24f, 0.30f, 0.36f, 0.42f, 0.48f};
    return table[rank - 1];
}

void GeniusesRepose::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_GENIUSES_REPOSE_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = getAtkBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void GeniusesRepose::onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_GENIUSES_REPOSE_CRIT_DMG_UP;
    buff.type = BUFF_CRIT_DMG_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.value = getCritDmgBoost();
    buff.duration = 3;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    character->removeBuffByBuffId(BUFFID_GENIUSES_REPOSE_CRIT_DMG_UP);
    character->addBuff(buff);
}