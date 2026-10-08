#include "WeAreWildfire.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

WeAreWildfire::WeAreWildfire(int rank)
{
    id = LIGHTCONE_ID_We_Are_Wildfire;
    name = "We Are Wildfire";
    classkey = "WeAreWildfire";
    this->rank = rank;
    path = PATH_PRESERVATION;
}

// 戦闘開始時に発動するが、戦闘シミュレータでは発動しない。
float WeAreWildfire::getHealRate() const
{
    const float table[] = {0.30f, 0.35f, 0.40f, 0.45f, 0.50f};
    return table[rank - 1];
}

float WeAreWildfire::getMigrationRate() const
{
    const float table[] = {0.08f, 0.10f, 0.12f, 0.14f, 0.16f};
    return table[rank - 1];
}

void WeAreWildfire::onBattleStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    for(Character* ally : ctx.getParty()) {
        BuffEntry burnDebuff = {};
        burnDebuff.sourceId = character->id;
        burnDebuff.uniqueId = -1;
        burnDebuff.either = DEBUFF;
        burnDebuff.buffId = BUFFID_WE_ARE_WILDFIRE_MIGRATION_UP;
        burnDebuff.type = BUFF_DMG_MIGRATION_UP;
        burnDebuff.isChar = true;
        burnDebuff.value = getMigrationRate();
        burnDebuff.duration = 5;
        burnDebuff.stack = -1;
        burnDebuff.ableCount = -1;
        burnDebuff.durationType = DURATION_TYPE_TURN;

        ally->addBuff(burnDebuff);
    }

    BuffEntry healBuff = {};
    healBuff.sourceId = character->id;
    healBuff.uniqueId = -1;
    healBuff.either = BUFF;
    healBuff.buffId = BUFFID_WE_ARE_WILDFIRE_HEAL_UP_EXPLAIN;
    healBuff.type = BUFF_DEBUFF_MAX;
    healBuff.isChar = true;
    healBuff.value = getHealRate();
    healBuff.duration = -1;
    healBuff.stack = -1;
    healBuff.ableCount = -1;
    healBuff.durationType = DURATION_TYPE_FOREVER;

    character->addBuff(healBuff);
}

