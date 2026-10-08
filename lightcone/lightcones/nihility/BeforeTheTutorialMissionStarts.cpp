#include "BeforeTheTutorialMissionStarts.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"

BeforeTheTutorialMissionStarts::BeforeTheTutorialMissionStarts(int rank)
{
    id = LIGHTCONE_ID_Before_The_Tutorial_Mission_Starts;
    name = "Before the Tutorial Mission Starts";
    classkey = "BeforeTheTutorialMissionStarts";
    this->rank = rank;
    path = PATH_NIHILITY;
}

float BeforeTheTutorialMissionStarts::getEffectHitRate() const
{
    const float table[] = {0.20f, 0.25f, 0.30f, 0.35f, 0.40f};
    return table[rank - 1];
}

float BeforeTheTutorialMissionStarts::getEp() const
{
    const float table[] = {4.0f, 5.0f, 6.0f, 7.0f, 8.0f};
    return table[rank - 1];
}

void BeforeTheTutorialMissionStarts::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_BEFORE_THE_TUTORIAL_MISSION_STARTS_EFFECT_HIT_RATE_UP;
    buff.type = BUFF_EFFECT_HIT_UP;
    buff.isChar = true;
    buff.value = getEffectHitRate();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);

    BuffEntry buffEp = buff;
    buffEp.buffId = BUFFID_BEFORE_THE_TUTORIAL_MISSION_STARTS_EP_UP_EXPLAIN;
    buffEp.value = getEp();
    character->addBuff(buffEp);
}

void BeforeTheTutorialMissionStarts::onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    for (Enemy* enemy : targetEnemies)
    {
        if(enemy->isDebuffActive(DEBUFF_DEF_DOWN))
        {
            character->gainEP(getEp());
        }
    }
}


