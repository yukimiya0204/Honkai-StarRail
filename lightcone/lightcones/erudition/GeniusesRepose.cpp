#include "GeniusesRepose.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

GeniusesRepose::GeniusesRepose(int rank)
{
    id = lightcone_ID_Geniuses_Repose;
    name = "Geniuses' Repose";
    classkey = "GeniusesRepose";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ERUDITION;
}





void GeniusesRepose::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_GENIUSES_REPOSE_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = mTable.getAtkBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void GeniusesRepose::onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_GENIUSES_REPOSE_CRIT_DMG_UP;
    buff.type = BUFF_CRIT_DMG_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.value = mTable.getCritDmgBoostTables();
    buff.duration = 3;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    character->removeBuffByBuffId(BUFFID_GENIUSES_REPOSE_CRIT_DMG_UP);
    character->addBuff(buff);
}