#include "RiverFlowsInSpring.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

RiverFlowsInSpring::RiverFlowsInSpring(int rank)
{
    id = LIGHTCONE_ID_River_Flows_In_Spring;
    name = "River Flows in Spring";
    classkey = "RiverFlowsInSpring";
    this->rank = rank;
    path = PATH_THEHUNT;
}

float RiverFlowsInSpring::getSpdBoost() const
{
    const float table[] = {0.08f, 0.09f, 0.10f, 0.11f, 0.12f};
    return table[rank - 1];
}

float RiverFlowsInSpring::getDmgBoost() const
{
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

void RiverFlowsInSpring::applyBuffs(BattleContext& ctx, bool isTurnEnd)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry spdBuff = {};
    spdBuff.sourceId = character->id;
    spdBuff.uniqueId = -1;
    spdBuff.either = BUFF;
    spdBuff.buffId = BUFFID_RIVER_FLOWS_IN_SPRING_SPD_UP;
    spdBuff.type = BUFF_SPD_UP;
    spdBuff.isChar = true;
    spdBuff.isOwnBuff = isTurnEnd;
    spdBuff.value = getSpdBoost();
    spdBuff.duration = -1;
    spdBuff.stack = -1;
    spdBuff.ableCount = -1;
    spdBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(spdBuff);

    BuffEntry dmgBuff = spdBuff;
    dmgBuff.buffId = BUFFID_RIVER_FLOWS_IN_SPRING_DMG_UP;
    dmgBuff.type = BUFF_ALL_DMG_UP;
    dmgBuff.value = getDmgBoost();
    character->addBuff(dmgBuff);
}

void RiverFlowsInSpring::onBattleStart(BattleContext& ctx )
{
    Character* character = ctx.getCharacterByLightCone(*this);
    applyBuffs(ctx, false);
}

void RiverFlowsInSpring::onHit(BattleContext& ctx , Enemy*)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    character->removeBuffByBuffId(BUFFID_RIVER_FLOWS_IN_SPRING_SPD_UP);
    character->removeBuffByBuffId(BUFFID_RIVER_FLOWS_IN_SPRING_DMG_UP);
    suspended = true;
}

void RiverFlowsInSpring::onMyTurnEnd(BattleContext& ctx , std::vector<Enemy*>&)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    applyBuffs(ctx, true);
}