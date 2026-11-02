#include "BeforeTheTutorialMissionStarts.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"

BeforeTheTutorialMissionStarts::BeforeTheTutorialMissionStarts(int rank)
{
    id = lightcone_ID_Before_The_Tutorial_Mission_Starts;
    name = "Before the Tutorial Mission Starts";
    classkey = "BeforeTheTutorialMissionStarts";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_NIHILITY;
}





void BeforeTheTutorialMissionStarts::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_BEFORE_THE_TUTORIAL_MISSION_STARTS_EFFECT_HIT_RATE_UP;
    buff.type = BUFF_EFFECT_HIT_UP;
    buff.isChar = true;
    buff.value = mTable.getEffectHitRateTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);

    BuffEntry buffEp = buff;
    buffEp.buffId = BUFFID_BEFORE_THE_TUTORIAL_MISSION_STARTS_EP_UP_EXPLAIN;
    buffEp.type = BUFF_DEBUFF_MAX;
    buffEp.value = mTable.getEpTables();
    character->addBuff(buffEp);
}

void BeforeTheTutorialMissionStarts::onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    for (Enemy* enemy : targetEnemies)
    {
        if(enemy->isBuffTypeActive(DEBUFF_DEF_DOWN))
        {
            character->gainEP(mTable.getEpTables());
        }
    }
}


