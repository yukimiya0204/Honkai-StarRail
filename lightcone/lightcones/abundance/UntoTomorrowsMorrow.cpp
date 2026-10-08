#include "UntoTomorrowsMorrow.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

UntoTomorrowsMorrow::UntoTomorrowsMorrow(int rank)
{
    id = LIGHTCONE_ID_Unto_Tomorrows_Morrow;
    name = "Unto Tomorrow's Morrow";
    classkey = "UntoTomorrowsMorrow";
    this->rank = rank;
    path = PATH_ABUNDANCE;
}

float UntoTomorrowsMorrow::getHealingBoost() const
{
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

float UntoTomorrowsMorrow::getDmgBoost() const
{
    const float table[] = {0.12f, 0.14f, 0.16f, 0.18f, 0.20f};
    return table[rank - 1];
}

void UntoTomorrowsMorrow::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_UNTO_TOMORROWS_MORROW_HEALING_RATE_UP;
    buff.type = BUFF_HEALING_RATE_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = getHealingBoost();
    buff.duration = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    character->addBuff(buff);
}

void UntoTomorrowsMorrow::applyDmgBoost(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_UNTO_TOMORROWS_MORROW_DMG_ALL_UP;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = getDmgBoost();
    buff.duration = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    character->addBuff(buff);
}

void UntoTomorrowsMorrow::onBattleStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    applyDmgBoost(ctx);
}

void UntoTomorrowsMorrow::onTurnStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    for(Character* c : ctx.getParty())
    {
        if(!(c->status.CurrentHp * 2 > c->status.MaxHp))
        {
            if(character->isBuffActive(BUFFID_UNTO_TOMORROWS_MORROW_DMG_ALL_UP)) 
            {
                character->removeBuffByBuffId(BUFFID_UNTO_TOMORROWS_MORROW_DMG_ALL_UP);
            }
            return;
        }
    }

    applyDmgBoost(ctx);
}