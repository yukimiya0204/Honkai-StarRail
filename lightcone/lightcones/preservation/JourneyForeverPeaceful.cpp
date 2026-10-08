#include "JourneyForeverPeaceful.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

JourneyForeverPeaceful::JourneyForeverPeaceful(int rank)
{
    id = LIGHTCONE_ID_Journey_Forever_Peaceful;
    name = "Journey, Forever Peaceful";
    classkey = "JourneyForeverPeaceful";
    this->rank = rank;
    path = PATH_PRESERVATION;
}

float JourneyForeverPeaceful::getShieldBoost() const
{
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

float JourneyForeverPeaceful::getDmgBoost() const
{
    const float table[] = {0.12f, 0.14f, 0.16f, 0.18f, 0.20f};
    return table[rank - 1];
}

void JourneyForeverPeaceful::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_JOURNEY_FOREVER_PEACEFUL_SHIELD_UP;
    buff.type = BUFF_SHIELD_BOOST_UP;
    buff.isChar = true;
    buff.value = getShieldBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    character->addBuff(buff);
}

void JourneyForeverPeaceful::onTurnStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*> party = ctx.getParty();
    bool HaveShield = std::any_of(party.begin(), party.end(), [](Character* c) {
        return c->status.Shield > 0;
    });

    if(!character->isBuffActive(BUFFID_JOURNEY_FOREVER_PEACEFUL_DMG_ALL_UP) && HaveShield)
    {
        BuffEntry buff = {};
        buff.sourceId = character->id;
        buff.uniqueId = -1;
        buff.either = BUFF;
        buff.buffId = BUFFID_JOURNEY_FOREVER_PEACEFUL_DMG_ALL_UP;
        buff.type = BUFF_ALL_DMG_UP;
        buff.isChar = true;
        buff.value = getDmgBoost();
        buff.duration = -1;
        buff.stack = -1;
        buff.ableCount = -1;
        buff.durationType = DURATION_TYPE_FOREVER;
        character->addBuff(buff);
    }
    else if(character->isBuffActive(BUFFID_JOURNEY_FOREVER_PEACEFUL_DMG_ALL_UP) && !HaveShield)
    {
        character->removeBuffByBuffId(BUFFID_JOURNEY_FOREVER_PEACEFUL_DMG_ALL_UP);
    }
}