#include "ResolutionShinesAsPearlsOfSweat.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\battle\damage\DamageCalc.h"
#include "..\..\..\battle\BattleContext.h"

ResolutionShinesAsPearlsOfSweat::ResolutionShinesAsPearlsOfSweat(int rank)
{
    id = LIGHTCONE_ID_Resolution_Shines_As_Pearls_Of_Sweat;
    name = "Resolution Shines As Pearls of Sweat";
    classkey = "ResolutionShinesAsPearlsOfSweat";
    this->rank = rank;
    path = PATH_NIHILITY;
}

float ResolutionShinesAsPearlsOfSweat::getDefDownBoost() const
{
    const float table[] = {0.12f, 0.13f, 0.14f, 0.15f, 0.16f};
    return table[rank - 1];
}

float ResolutionShinesAsPearlsOfSweat::getBaseRate() const
{
    const float table[] = {0.60f, 0.70f, 0.80f, 0.90f, 1.00f};
    return table[rank - 1];
}

void ResolutionShinesAsPearlsOfSweat::onWarmerInspectEnemy(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(!enemy->isBuffActive(BUFFID_RESOLUTION_SHINES_AS_PEARLS_OF_SWEAT_DEF_DOWN))
    {
        Damage d;
        float rate = d.DebuffHitRate_calc(
            getBaseRate(),
            character->status.EffectHit,
            enemy->status.EffectRes,
            0.0f
        );

        if(rate >= RandomGen::getRandomFloat())
        {
            BuffEntry buff = {};
            buff.sourceId = character->id;
            buff.uniqueId = -1;
            buff.either = BUFF;
            buff.buffId = BUFFID_RESOLUTION_SHINES_AS_PEARLS_OF_SWEAT_DEF_DOWN;
            buff.type = DEBUFF_DEF_DOWN;
            buff.isChar = true;
            buff.value = getDefDownBoost();
            buff.duration = 1;
            buff.stack = -1;
            buff.ableCount = -1;
            buff.durationType = DURATION_TYPE_TURN;
            enemy->addBuff(buff);
        }
    }
}