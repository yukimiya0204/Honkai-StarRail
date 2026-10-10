#include "PastAndFuture.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\battle\ActionPoints.h"

PastAndFuture::PastAndFuture(int rank)
{
    id = LIGHTCONE_ID_Past_And_Future;
    name = "Past and Future";
    classkey = "PastAndFuture";
    this->rank = rank;
    path = PATH_HARMONY;
}

float PastAndFuture::getDmgBoost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

Character* PastAndFuture::getNextAlly(BattleContext& ctx) const
{
    Character* character = ctx.getCharacterByLightCone(*this);
    ActionPoints& actionPoints = ctx.getActionPoints();
    actionPoints.ActionValue_calc();

    Character* nextAlly = nullptr;
    std::vector<TurnUnit> turnUnits = actionPoints.getUnit();

    for (const TurnUnit& unit : turnUnits) 
    {
        if (!unit.isCharacter || unit.unit == character) continue;
        nextAlly = static_cast<Character*>(unit.unit);
    }
    return nextAlly;
}

void PastAndFuture::onWarmerSkillEnd(BattleContext& ctx, std::vector<Enemy*>&, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    Character* nextAlly = getNextAlly(ctx);
    if (nextAlly == nullptr) return;

    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_PAST_AND_FUTURE_DMG_UP;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.value = getDmgBoost();
    buff.duration = 1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    
    nextAlly->removeBuffByBuffId(BUFFID_PAST_AND_FUTURE_DMG_UP);
    nextAlly->addBuff(buff);
}