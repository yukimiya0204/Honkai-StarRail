#include "ADreamScentedInWheat.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

ADreamScentedInWheat::ADreamScentedInWheat(int rank)
{
    id = LIGHTCONE_ID_A_Dream_Scented_In_Wheat;
    name = "A Dream Scented in Wheat";
    classkey = "ADreamScentedInWheat";
    this->rank = rank;
    path = PATH_ERUDITION;
}

float ADreamScentedInWheat::getCritRateBoost() const
{
    const float table[] = {0.12f, 0.14f, 0.16f, 0.18f, 0.20f};
    return table[rank - 1];
}

float ADreamScentedInWheat::getUltAndFollowUpBoost() const
{
    const float table[] = {0.24f, 0.28f, 0.32f, 0.36f, 0.40f};
    return table[rank - 1];
}

void ADreamScentedInWheat::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry critBuff = {};
    critBuff.sourceId = character->id;
    critBuff.uniqueId = -1;
    critBuff.either = BUFF;
    critBuff.buffId = BUFFID_A_DREAM_SCENTED_IN_WHEAT_CRIT_RATE_UP;
    critBuff.type = BUFF_CRIT_RATE_UP;
    critBuff.isChar = true;
    critBuff.value = getCritRateBoost();
    critBuff.duration = -1;
    critBuff.stack = -1;
    critBuff.ableCount = -1;
    critBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(critBuff);

    BuffEntry followDmgBuff = {};
    followDmgBuff.sourceId = character->id;
    followDmgBuff.uniqueId = -1;
    followDmgBuff.either = BUFF;
    followDmgBuff.buffId = BUFFID_A_DREAM_SCENTED_IN_WHEAT_FOLLOW_DMG_UP;
    followDmgBuff.type = BUFF_FOLLOW_DMG_UP;
    followDmgBuff.isChar = true;
    followDmgBuff.value = getUltAndFollowUpBoost();
    followDmgBuff.duration = -1;
    followDmgBuff.stack = -1;
    followDmgBuff.ableCount = -1;
    followDmgBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(followDmgBuff);

    BuffEntry ultDmgBuff = {};
    ultDmgBuff.sourceId = character->id;
    ultDmgBuff.uniqueId = -1;
    ultDmgBuff.either = BUFF;
    ultDmgBuff.buffId = BUFFID_A_DREAM_SCENTED_IN_WHEAT_ULT_DMG_UP;
    ultDmgBuff.type = BUFF_ULT_DMG_UP;
    ultDmgBuff.isChar = true;
    ultDmgBuff.value = getUltAndFollowUpBoost();
    ultDmgBuff.duration = -1;
    ultDmgBuff.stack = -1;
    ultDmgBuff.ableCount = -1;
    ultDmgBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(ultDmgBuff);
}
