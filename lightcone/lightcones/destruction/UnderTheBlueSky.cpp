#include "UnderTheBlueSky.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

UnderTheBlueSky::UnderTheBlueSky(int rank)
{
    id = LIGHTCONE_ID_Under_The_Blue_Sky;
    name = "Under the Blue Sky";
    classkey = "UnderTheBlueSky";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_DESTRUCTION;
}





void UnderTheBlueSky::onEquip(BattleContext& ctx, CharacterID characterId)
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
    buff.value = mTable.getAtkBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void UnderTheBlueSky::onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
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
    buff.value = mTable.getCritRateBoostTables();
    buff.duration = 3;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    character->removeBuffByBuffId(BUFFID_UNDER_THE_BLUE_SKY_CRIT_RATE_UP);
    character->addBuff(buff);
}