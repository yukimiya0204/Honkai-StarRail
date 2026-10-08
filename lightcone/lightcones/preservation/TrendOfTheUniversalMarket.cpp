#include "TrendOfTheUniversalMarket.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\battle\BattleContext.h"

TrendOfTheUniversalMarket::TrendOfTheUniversalMarket(int rank)
{
    id = LIGHTCONE_ID_Trend_Of_The_Universal_Market;
    name = "Trend of the Universal Market";
    classkey = "TrendOfTheUniversalMarket";
    this->rank = rank;
    path = PATH_PRESERVATION;
}

float TrendOfTheUniversalMarket::getDefBoost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

float TrendOfTheUniversalMarket::getBurnDamage() const
{
    const float table[] = {0.40f, 0.50f, 0.60f, 0.70f, 0.80f};
    return table[rank - 1];
}

float TrendOfTheUniversalMarket::getBaseRate() const
{
    const float table[] = {1.0f, 1.05f, 1.10f, 1.15f, 1.20f};
    return table[rank - 1];
}


void TrendOfTheUniversalMarket::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_TREND_OF_THE_UNIVERSAL_MARKET_DEF_UP;
    buff.type = BUFF_DEF_UP;
    buff.isChar = true;
    buff.value = getDefBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);

    BuffEntry buff2 = buff;
    buff2.buffId = BUFFID_TREND_OF_THE_UNIVERSAL_MARKET_BURN_EXPLAIN;
    buff2.type = BUFF_DEBUFF_MAX;
    buff2.value = getBurnDamage();
    character->addBuff(buff2);
}

void TrendOfTheUniversalMarket::onHit(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    Damage d;
    float rate = d.DebuffHitRate_calc
    (
        getBaseRate(),
        character->status.EffectHit,
        enemy->status.EffectRes,
        0.0f
    );

    if(rate >= RandomGen::getRandomFloat())
    {
        BuffEntry burnDebuff = {};
        burnDebuff.sourceId = character->id;
        burnDebuff.uniqueId = -1;
        burnDebuff.either = DEBUFF;
        burnDebuff.buffId = BUFFID_TREND_OF_THE_UNIVERSAL_MARKET_BURN;
        burnDebuff.type = BUFF_DEBUFF_MAX;
        burnDebuff.isChar = true;
        burnDebuff.isSkill = true;
        burnDebuff.isDoT = true;
        burnDebuff.value = getBurnDamage();
        burnDebuff.duration = 2;
        burnDebuff.stack = -1;
        burnDebuff.ableCount = -1;
        burnDebuff.durationType = DURATION_TYPE_TURN;

        enemy->removeBuffByBuffId(BUFFID_TREND_OF_THE_UNIVERSAL_MARKET_BURN);
        enemy->addBuff(burnDebuff);
    }

}