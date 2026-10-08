#include "BoundlessChoreo.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"

BoundlessChoreo::BoundlessChoreo(int rank)
{
    id = LIGHTCONE_ID_Boundless_Choreo;
    name = "Boundless Choreo";
    classkey = "BoundlessChoreo";
    this->rank = rank;
    path = PATH_NIHILITY;
}

float BoundlessChoreo::getCritRateBoost() const
{
    const float table[] = {0.08f, 0.10f, 0.12f, 0.14f, 0.16f};
    return table[rank - 1];
}


float BoundlessChoreo::getCritDmgBoost() const
{
    const float table[] = {0.24f, 0.30f, 0.36f, 0.42f, 0.48f};
    return table[rank - 1];
}

void BoundlessChoreo::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry critRateBuff = {};
    critRateBuff.sourceId = character->id;
    critRateBuff.uniqueId = -1;
    critRateBuff.either = BUFF;
    critRateBuff.buffId = BUFFID_BOUNDLESS_CHOREO_CRIT_RATE_UP;
    critRateBuff.type = BUFF_CRIT_RATE_UP;
    critRateBuff.isChar = true;
    critRateBuff.value = getCritRateBoost();
    critRateBuff.duration = -1;
    critRateBuff.stack = -1;
    critRateBuff.ableCount = -1;
    critRateBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(critRateBuff);

    BuffEntry critDmgBuff = critRateBuff;
    critDmgBuff.buffId = BUFFID_BOUNDLESS_CHOREO_CRIT_DMG_UP_EXPLAIN;
    critDmgBuff.value = getCritDmgBoost();
    character->addBuff(critDmgBuff);
}

void BoundlessChoreo::onInspectEnemy(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(enemy->isDebuffActive(DEBUFF_DEF_DOWN) || enemy->isDebuffActive(DEBUFF_SPD_DOWN))
    {
        character->status.CritDmg += getCritDmgBoost();
        isActivated = true;
    }
}

void BoundlessChoreo::onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(isActivated)
    {
        character->status.CritDmg -= getCritDmgBoost();
        isActivated = false;
    }
}