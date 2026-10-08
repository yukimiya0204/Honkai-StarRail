#include "DestinysThreadsForewoven.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

DestinysThreadsForewoven::DestinysThreadsForewoven(int rank)
{
    id = LIGHTCONE_ID_Destiny_s_Threads_Forewoven;
    name = "Destiny's Threads Forewoven";
    classkey = "DestinysThreadsForewoven";
    this->rank = rank;
    path = PATH_PRESERVATION;

    maxStack = static_cast<int>(maxDmgBoost() / getDmgBoost());
}

float DestinysThreadsForewoven::getEffectRes() const
{
    const float table[] = {0.12f, 0.14f, 0.16f, 0.18f, 0.20f};
    return table[rank - 1];
}

float DestinysThreadsForewoven::getDmgBoost() const
{
    const float table[] = {0.008f, 0.009f, 0.010f, 0.011f, 0.012f};
    return table[rank - 1];
}

float DestinysThreadsForewoven::maxDmgBoost() const
{
    const float table[] = {0.32f, 0.36f, 0.40f, 0.44f, 0.48f};
    return table[rank - 1];
}

void DestinysThreadsForewoven::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_DESTINYS_THREADS_FOREWOVEN_EFFECT_RES_UP;
    buff.type = BUFF_EFFECT_RES_UP;
    buff.isChar = true;
    buff.value = getEffectRes();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    
    character->addBuff(buff);
}

void DestinysThreadsForewoven::onBattleStart(BattleContext& ctx )
{
    Character* character = ctx.getCharacterByLightCone(*this);
    int stack = character->status.RealDef / threshold;

    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_DESTINYS_THREADS_FOREWOVEN_DMG_ALL_UP;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isChar = true;
    buff.value = std::min(getDmgBoost() * stack, maxDmgBoost());
    buff.duration = -1;
    buff.stack = std::min(stack, maxStack);
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    
    character->addBuff(buff);
}

void DestinysThreadsForewoven::onTurnStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry& buff = character->getBuff(BUFFID_DESTINYS_THREADS_FOREWOVEN_DMG_ALL_UP);
    character->removeBuffEffect(buff);
    int stack = character->status.RealDef / threshold;

    buff.value = std::min(getDmgBoost() * stack, maxDmgBoost());
    buff.stack = std::min(stack, maxStack);
    character->applyBuffEffect(buff);
}