#include "TodayIsAnotherPeacefulDay.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

TodayIsAnotherPeacefulDay::TodayIsAnotherPeacefulDay(int rank)
{
    id = LIGHTCONE_ID_Today_Is_Another_Peaceful_Day;
    name = "Today Is Another Peaceful Day";
    classkey = "TodayIsAnotherPeacefulDay";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ERUDITION;
}



void TodayIsAnotherPeacefulDay::onBattleStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_TODAY_IS_ANOTHER_PEACEFUL_DAY_DMG_UP;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isChar = true;
    buff.value = static_cast<float>(std::min(static_cast<int>(character->status.AbleEP), mTable.getMaxStack())) * mTable.getDamagePerEnergyTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}