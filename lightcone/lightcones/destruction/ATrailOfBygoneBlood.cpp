#include "ATrailOfBygoneBlood.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

ATrailOfBygoneBlood::ATrailOfBygoneBlood(int rank)
{
    id = LIGHTCONE_ID_A_Trail_Of_Bygone_Blood;
    name = "A Trail of Bygone Blood";
    classkey = "ATrailOfBygoneBlood";
    this->rank = rank;
    path = PATH_DESTRUCTION;
}

float ATrailOfBygoneBlood::getCritRateBoost() const
{
    const float table[] = {0.12f, 0.14f, 0.16f, 0.18f, 0.20f};
    return table[rank - 1];
}

float ATrailOfBygoneBlood::getSkillAndUltDmgBoost() const
{
    const float table[] = {0.24f, 0.28f, 0.32f, 0.36f, 0.40f};
    return table[rank - 1];
}

void ATrailOfBygoneBlood::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry critBuff = {};
    critBuff.sourceId = character->id;
    critBuff.uniqueId = -1;
    critBuff.either = BUFF;
    critBuff.buffId = BUFFID_A_TRAIL_OF_BYGONE_BLOOD_CRIT_RATE_UP;
    critBuff.type = BUFF_CRIT_RATE_UP;
    critBuff.isChar = true;
    critBuff.value = getCritRateBoost();
    critBuff.duration = -1;
    critBuff.stack = -1;
    critBuff.ableCount = -1;
    critBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(critBuff);

    BuffEntry skillBuff = critBuff;
    skillBuff.buffId = BUFFID_A_TRAIL_OF_BYGONE_BLOOD_SKILL_DMG_UP;
    skillBuff.type = BUFF_SKILL_DMG_UP;
    skillBuff.value = getSkillAndUltDmgBoost();
    character->addBuff(skillBuff);

    BuffEntry ultBuff = skillBuff;
    ultBuff.buffId = BUFFID_A_TRAIL_OF_BYGONE_BLOOD_ULT_DMG_UP;
    ultBuff.type = BUFF_ULT_DMG_UP;
    character->addBuff(ultBuff);
}