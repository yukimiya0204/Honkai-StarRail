#include "UnderTheBlueSky.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

UnderTheBlueSky::UnderTheBlueSky(int rank)
{
    id = LIGHTCONE_ID_Under_The_Blue_Sky;
    name = "Under the Blue Sky";
    classkey = "UnderTheBlueSky";
    this->rank = rank;
    path = PATH_DESTRUCTION;
}

float UnderTheBlueSky::getAtkBoost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

float UnderTheBlueSky::getCritRateBoost() const
{
    const float table[] = {0.12f, 0.14f, 0.16f, 0.18f, 0.20f};
    return table[rank - 1];
}

void UnderTheBlueSky::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_UNDER_THE_BLUE_SKY_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = getAtkBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void UnderTheBlueSky::onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_UNDER_THE_BLUE_SKY_CRIT_RATE_UP;
    buff.type = BUFF_CRIT_RATE_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = false;
    buff.isDoT = false;
    buff.value = getCritRateBoost();
    buff.duration = 3;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    character->removeBuffByBuffId(BUFFID_UNDER_THE_BLUE_SKY_CRIT_RATE_UP);
    character->addBuff(buff);
}