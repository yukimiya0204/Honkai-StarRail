#include "ForTomorrowsJourney.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

ForTomorrowsJourney::ForTomorrowsJourney(int rank)
{
    id = lightcone_ID_For_Tomorrows_Journey;
    name = "For Tomorrow's Journey";
    classkey = "ForTomorrowsJourney";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_HARMONY;
}





void ForTomorrowsJourney::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_FOR_TOMORROWS_JOURNEY_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = mTable.getAtkBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void ForTomorrowsJourney::onWarmerUltimateEnd(BattleContext& ctx , std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_FOR_TOMORROWS_JOURNEY_DMG_UP;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.value = mTable.getDmgBoostTables();
    buff.duration = 1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    
    character->removeBuffByBuffId(BUFFID_FOR_TOMORROWS_JOURNEY_DMG_UP);
    character->addBuff(buff);
}