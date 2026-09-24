#include "InPursuitOfTheWind.h"
#include "../../../character/Character.h"
#include "../../../battle/BattleContext.h"

InPursuitOfTheWind::InPursuitOfTheWind(int rank)
{
    id = LIGHTCONE_ID_In_Pursuit_Of_The_Wind;
    name = "In Pursuit of the Wind";
    classkey = "InPursuitOfTheWind";
    this->rank = rank;
    path = PATH_HARMONY;
}

float InPursuitOfTheWind::getBreakEffectBoost() const
{
    const float table[] = {0.16f, 0.18f, 0.20f, 0.22f, 0.24f};
    return table[rank - 1];
}

void InPursuitOfTheWind::onBattleStart(Character*, BattleContext& ctx)
{
    BuffEntry buff = {};
    buff.sourceId = id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_IN_PURSUIT_OF_THE_WIND_BREAK_EFFECT_UP;
    buff.type = BUFF_BREAK_EFFECT_UP;
    buff.isChar = true;
    buff.value = getBreakEffectBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    for (Character* member : ctx.getParty()) 
    {
        member->addBuff(buff);
    }
}