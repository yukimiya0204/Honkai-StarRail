#include "ATrailOfBygoneBlood.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

ATrailOfBygoneBlood::ATrailOfBygoneBlood(int rank)
{
    id = lightcone_ID_A_Trail_Of_Bygone_Blood;
    name = "A Trail of Bygone Blood";
    classkey = "ATrailOfBygoneBlood";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_DESTRUCTION;
}





void ATrailOfBygoneBlood::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry critBuff = {};
    critBuff.sourceId = character->id;
    critBuff.uniqueId = -1;
    critBuff.either = BUFF;
    critBuff.buffId = BUFFID_A_TRAIL_OF_BYGONE_BLOOD_CRIT_RATE_UP;
    critBuff.type = BUFF_CRIT_RATE_UP;
    critBuff.isChar = true;
    critBuff.value = mTable.getCritRateBoostTables();
    critBuff.duration = -1;
    critBuff.stack = -1;
    critBuff.ableCount = -1;
    critBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(critBuff);

    BuffEntry skillBuff = critBuff;
    skillBuff.buffId = BUFFID_A_TRAIL_OF_BYGONE_BLOOD_SKILL_DMG_UP;
    skillBuff.type = BUFF_SKILL_DMG_UP;
    skillBuff.value = mTable.getSkillAndUltDmgBoostTables();
    character->addBuff(skillBuff);

    BuffEntry ultBuff = skillBuff;
    ultBuff.buffId = BUFFID_A_TRAIL_OF_BYGONE_BLOOD_ULT_DMG_UP;
    ultBuff.type = BUFF_ULT_DMG_UP;
    character->addBuff(ultBuff);
}