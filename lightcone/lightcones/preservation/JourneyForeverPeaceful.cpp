#include "JourneyForeverPeaceful.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

JourneyForeverPeaceful::JourneyForeverPeaceful(int rank)
{
    id = lightcone_ID_Journey_Forever_Peaceful;
    name = "Journey, Forever Peaceful";
    classkey = "JourneyForeverPeaceful";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_PRESERVATION;
}





void JourneyForeverPeaceful::onEquip(CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_JOURNEY_FOREVER_PEACEFUL_SHIELD_UP;
    buff.type = BUFF_SHIELD_BOOST_UP;
    buff.isChar = true;
    buff.value = mTable.getShieldBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    character->addBuff(buff);
}

void JourneyForeverPeaceful::onTurnStart(CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    std::vector<Character*> party = g_ctx->getParty();
    bool haveShield = std::any_of(party.begin(), party.end(), [](Character* c) {
        return c->status.shield > 0;
    });

    if(!character->isBuffIdActive(BUFFID_JOURNEY_FOREVER_PEACEFUL_DMG_ALL_UP) && haveShield)
    {
        BuffEntry buff = {};
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_JOURNEY_FOREVER_PEACEFUL_DMG_ALL_UP;
        buff.type = BUFF_ALL_DMG_UP;
        buff.isChar = true;
        buff.value = mTable.getDmgBoostTables();
        buff.duration = -1;
        buff.stack = -1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        character->addBuff(buff);
    }
    else if(character->isBuffIdActive(BUFFID_JOURNEY_FOREVER_PEACEFUL_DMG_ALL_UP) && !haveShield)
    {
        character->removeBuffByBuffId(BUFFID_JOURNEY_FOREVER_PEACEFUL_DMG_ALL_UP);
    }
}