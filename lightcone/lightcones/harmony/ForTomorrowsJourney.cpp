#include "ForTomorrowsJourney.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

ForTomorrowsJourney::ForTomorrowsJourney(int rank)
{
    id = LIGHTCONE_ID_For_Tomorrows_Journey;
    name = "For Tomorrow's Journey";
    classkey = "ForTomorrowsJourney";
    this->rank = rank;
    path = PATH_HARMONY;
}

float ForTomorrowsJourney::getAtkBoost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

float ForTomorrowsJourney::getDmgBoost() const
{
    const float table[] = {0.18f, 0.21f, 0.24f, 0.27f, 0.30f};
    return table[rank - 1];
}

void ForTomorrowsJourney::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_FOR_TOMORROWS_JOURNEY_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = getAtkBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void ForTomorrowsJourney::onWarmerUltimateEnd(BattleContext& ctx , std::vector<Enemy*>&)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_FOR_TOMORROWS_JOURNEY_DMG_UP;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.value = getDmgBoost();
    buff.duration = 1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    
    character->removeBuffByBuffId(BUFFID_FOR_TOMORROWS_JOURNEY_DMG_UP);
    character->addBuff(buff);
}