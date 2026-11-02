#include "RiverFlowsInSpring.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

RiverFlowsInSpring::RiverFlowsInSpring(int rank)
{
    id = lightcone_ID_River_Flows_In_Spring;
    name = "River Flows in Spring";
    classkey = "RiverFlowsInSpring";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_THEHUNT;
}





void RiverFlowsInSpring::applyBuffs(BattleContext& ctx)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry spdBuff = {};
    spdBuff.sourceId = character->id;
    spdBuff.uniqueId = -1;
    spdBuff.either = BUFF;
    spdBuff.buffId = BUFFID_RIVER_FLOWS_IN_SPRING_SPD_UP;
    spdBuff.type = BUFF_SPD_UP;
    spdBuff.isChar = true;
    spdBuff.isOwnBuff = false;
    spdBuff.value = mTable.getSpdBoostTables();
    spdBuff.duration = -1;
    spdBuff.stack = -1;
    spdBuff.ableCount = -1;
    spdBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(spdBuff);

    BuffEntry dmgBuff = spdBuff;
    dmgBuff.buffId = BUFFID_RIVER_FLOWS_IN_SPRING_DMG_UP;
    dmgBuff.type = BUFF_ALL_DMG_UP;
    dmgBuff.value = mTable.getDmgBoostTables();
    character->addBuff(dmgBuff);
}

void RiverFlowsInSpring::onBattleStart(BattleContext& ctx , CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    applyBuffs(ctx);
}

void RiverFlowsInSpring::onHit(BattleContext& ctx , Enemy*, CharacterID characterId)
{
    if(!isBuffActive) return;
    Character* character = ctx.getCharacterBylightcone(*this);
    character->removeBuffByBuffId(BUFFID_RIVER_FLOWS_IN_SPRING_SPD_UP);
    character->removeBuffByBuffId(BUFFID_RIVER_FLOWS_IN_SPRING_DMG_UP);
    isBuffActive = false;
}

void RiverFlowsInSpring::onMyTurnEnd(BattleContext& ctx , std::vector<Enemy*>&, CharacterID characterId)
{
    if(isBuffActive) return;
    Character* character = ctx.getCharacterBylightcone(*this);
    applyBuffs(ctx);
    isBuffActive = true;
}