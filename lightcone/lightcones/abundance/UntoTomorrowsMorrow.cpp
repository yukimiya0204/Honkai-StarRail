#include "UntoTomorrowsMorrow.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

UntoTomorrowsMorrow::UntoTomorrowsMorrow(int rank)
{
    id = lightcone_ID_Unto_Tomorrows_Morrow;
    name = "Unto Tomorrow's Morrow";
    classkey = "UntoTomorrowsMorrow";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ABUNDANCE;
}





void UntoTomorrowsMorrow::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
    buff.value = mTable.getHealingBoostTables();
    buff.duration = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    character->addBuff(buff);
}

void UntoTomorrowsMorrow::applyDmgBoost(BattleContext& ctx)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
    buff.value = mTable.getDmgBoostTables();
    buff.duration = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    character->addBuff(buff);
}

void UntoTomorrowsMorrow::onBattleStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    applyDmgBoost(ctx);
}

void UntoTomorrowsMorrow::onTurnStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    for(Character* c : ctx.getParty())
    {
        if(!(c->status.CurrentHp * 2 > c->status.MaxHp))
        {
            if(character->isBuffIdActive(BUFFID_UNTO_TOMORROWS_MORROW_DMG_ALL_UP)) 
            {
                character->removeBuffByBuffId(BUFFID_UNTO_TOMORROWS_MORROW_DMG_ALL_UP);
            }
            return;
        }
    }

    applyDmgBoost(ctx);
}