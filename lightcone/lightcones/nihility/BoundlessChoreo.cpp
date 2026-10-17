#include "BoundlessChoreo.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"

BoundlessChoreo::BoundlessChoreo(int rank)
{
    id = LIGHTCONE_ID_Boundless_Choreo;
    name = "Boundless Choreo";
    classkey = "BoundlessChoreo";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_NIHILITY;
}






void BoundlessChoreo::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry critRateBuff = {};
    critRateBuff.sourceId = character->id;
    critRateBuff.uniqueId = -1;
    critRateBuff.either = BUFF;
    critRateBuff.buffId = BUFFID_BOUNDLESS_CHOREO_CRIT_RATE_UP;
    critRateBuff.type = BUFF_CRIT_RATE_UP;
    critRateBuff.isChar = true;
    critRateBuff.value = mTable.getCritRateBoostTables();
    critRateBuff.duration = -1;
    critRateBuff.stack = -1;
    critRateBuff.ableCount = -1;
    critRateBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(critRateBuff);

    BuffEntry critDmgBuff = critRateBuff;
    critDmgBuff.buffId = BUFFID_BOUNDLESS_CHOREO_CRIT_DMG_UP_EXPLAIN;
    critDmgBuff.value = mTable.getCritDmgBoostTables();
    character->addBuff(critDmgBuff);
}

void BoundlessChoreo::onInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(enemy->isDebuffActive(DEBUFF_DEF_DOWN) || enemy->isDebuffActive(DEBUFF_SPD_DOWN))
    {
        character->status.CritDmg += mTable.getCritDmgBoostTables();
        isActivated = true;
    }
}

void BoundlessChoreo::onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(isActivated)
    {
        character->status.CritDmg -= mTable.getCritDmgBoostTables();
        isActivated = false;
    }
}