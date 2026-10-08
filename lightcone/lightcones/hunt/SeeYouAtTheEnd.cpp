#include "SeeYouAtTheEnd.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

SeeYouAtTheEnd::SeeYouAtTheEnd(int rank)
{
    id = LIGHTCONE_ID_See_You_At_The_End;
    name = "See You at the End";
    classkey = "SeeYouAtTheEnd";
    this->rank = rank;
    path = PATH_THEHUNT;
}

float SeeYouAtTheEnd::getCritDmgBoost() const
{
    const float table[] = {0.24f, 0.28f, 0.32f, 0.36f, 0.40f};
    return table[rank - 1];
}

float SeeYouAtTheEnd::getDmgBoost() const
{
    const float table[] = {0.24f, 0.28f, 0.32f, 0.36f, 0.40f};
    return table[rank - 1];
}

void SeeYouAtTheEnd::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry critBuff = {};
    critBuff.sourceId = character->id;
    critBuff.uniqueId = -1;
    critBuff.either = BUFF;
    critBuff.buffId = BUFFID_SEE_YOU_AT_THE_END_CRIT_DMG_UP;
    critBuff.type = BUFF_CRIT_DMG_UP;
    critBuff.isChar = true;
    critBuff.value = getCritDmgBoost();
    critBuff.duration = -1;
    critBuff.stack = -1;
    critBuff.ableCount = -1;
    critBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(critBuff);

    BuffEntry skillBuff = critBuff;
    skillBuff.buffId = BUFFID_SEE_YOU_AT_THE_END_SKILL_DMG_UP;
    skillBuff.type = BUFF_SKILL_DMG_UP;
    skillBuff.value = getDmgBoost();
    character->addBuff(skillBuff);

    BuffEntry followBuff = skillBuff;
    followBuff.buffId = BUFFID_SEE_YOU_AT_THE_END_FOLLOW_DMG_UP;
    followBuff.type = BUFF_FOLLOW_DMG_UP;
    character->addBuff(followBuff);
}