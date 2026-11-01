#include "DestinysThreadsForewoven.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

DestinysThreadsForewoven::DestinysThreadsForewoven(int rank)
{
    id = lightcone_ID_Destiny_s_Threads_Forewoven;
    name = "Destiny's Threads Forewoven";
    classkey = "DestinysThreadsForewoven";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_PRESERVATION;

}







void DestinysThreadsForewoven::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_DESTINYS_THREADS_FOREWOVEN_EFFECT_RES_UP;
    buff.type = BUFF_EFFECT_RES_UP;
    buff.isChar = true;
    buff.value = mTable.getEffectResTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    
    character->addBuff(buff);
}

void DestinysThreadsForewoven::onBattleStart(BattleContext& ctx , CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    int stack = character->status.RealDef / mTable.getThreshold();

    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_DESTINYS_THREADS_FOREWOVEN_DMG_ALL_UP;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isChar = true;
    buff.value = std::min(mTable.getDmgBoostTables() * stack, mTable.getMaxDmgBoostTables());
    buff.duration = -1;
    buff.stack = std::min(stack, mTable.getMaxStack());
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    
    character->addBuff(buff);
}

void DestinysThreadsForewoven::onTurnStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry* buff = character->getCharacterBuff(BUFFID_DESTINYS_THREADS_FOREWOVEN_DMG_ALL_UP);
    if(buff == nullptr)
    {
        printf("[DestinysThreadsForewoven::onTurnStart] Buff not found.\n");
        return;
    }
    character->removeBuffEffect(*buff);
    int stack = character->status.RealDef / mTable.getThreshold();

    buff->value = std::min(mTable.getDmgBoostTables() * stack, mTable.getMaxDmgBoostTables());
    buff->stack = std::min(stack, mTable.getMaxStack());
    character->applyBuffEffect(*buff);
}