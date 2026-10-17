#include "ResolutionShinesAsPearlsOfSweat.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\damage\DamageCalc.h"

ResolutionShinesAsPearlsOfSweat::ResolutionShinesAsPearlsOfSweat(int rank)
{
    id = LIGHTCONE_ID_Resolution_Shines_As_Pearls_Of_Sweat;
    name = "Resolution Shines As Pearls of Sweat";
    classkey = "ResolutionShinesAsPearlsOfSweat";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_NIHILITY;
}





void ResolutionShinesAsPearlsOfSweat::onWarmerInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(!enemy->isBuffActive(BUFFID_RESOLUTION_SHINES_AS_PEARLS_OF_SWEAT_DEF_DOWN))
    {
        float rate = mDamageCalc.DebuffHitRate_calc(
            mTable.getBaseRateTables(),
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
            buff.value = mTable.getDefDownBoostTables();
            buff.duration = 1;
            buff.stack = -1;
            buff.ableCount = -1;
            buff.durationType = DURATION_TYPE_TURN;
            enemy->addBuff(buff);
        }
    }
}