#include "TrendOfTheUniversalMarket.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\damage\DamageCalc.h"

TrendOfTheUniversalMarket::TrendOfTheUniversalMarket(int rank)
{
    id = lightcone_ID_Trend_Of_The_Universal_Market;
    name = "Trend of the Universal Market";
    classkey = "TrendOfTheUniversalMarket";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_PRESERVATION;
}

void TrendOfTheUniversalMarket::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_TREND_OF_THE_UNIVERSAL_MARKET_DEF_UP;
    buff.type = BUFF_DEF_UP;
    buff.isChar = true;
    buff.value = mTable.getDefBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);

    BuffEntry buff2 = buff;
    buff2.buffId = BUFFID_TREND_OF_THE_UNIVERSAL_MARKET_BURN_EXPLAIN;
    buff2.type = BUFF_DEBUFF_MAX;
    buff2.value = mTable.getBurnDamageTables();
    character->addBuff(buff2);
}

void TrendOfTheUniversalMarket::onHit(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    
    float rate = mDamageCalc.DebuffHitRate_calc
    (
        mTable.getBaseRateTables(),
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
        burnDebuff.value = mTable.getBurnDamageTables();
        burnDebuff.duration = 2;
        burnDebuff.stack = -1;
        burnDebuff.ableCount = -1;
        burnDebuff.durationType = DURATION_TYPE_TURN;

        enemy->removeBuffByBuffId(BUFFID_TREND_OF_THE_UNIVERSAL_MARKET_BURN);
        enemy->addBuff(burnDebuff);
    }

}