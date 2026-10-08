#include "TodayIsAnotherPeacefulDay.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

TodayIsAnotherPeacefulDay::TodayIsAnotherPeacefulDay(int rank)
{
    id = LIGHTCONE_ID_Today_Is_Another_Peaceful_Day;
    name = "Today Is Another Peaceful Day";
    classkey = "TodayIsAnotherPeacefulDay";
    this->rank = rank;
    path = PATH_ERUDITION;
}

float TodayIsAnotherPeacefulDay::getDamagePerEnergy() const
{
    const float table[] = {0.0020f, 0.0025f, 0.0030f, 0.0035f, 0.0040f};
    return table[rank - 1];
}

void TodayIsAnotherPeacefulDay::onBattleStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_TODAY_IS_ANOTHER_PEACEFUL_DAY_DMG_UP;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isChar = true;
    buff.value = static_cast<float>(std::min(static_cast<int>(character->status.AbleEP), maxStack)) * getDamagePerEnergy();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}