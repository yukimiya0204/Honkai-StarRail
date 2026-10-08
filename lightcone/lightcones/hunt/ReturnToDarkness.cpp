#include "ReturnToDarkness.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"

ReturnToDarkness::ReturnToDarkness(int rank)
{
    id = LIGHTCONE_ID_Return_To_Darkness;
    name = "Return to Darkness";
    classkey = "ReturnToDarkness";
    this->rank = rank;
    path = PATH_THEHUNT;
}

float ReturnToDarkness::getCritRateBoost() const
{
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

float ReturnToDarkness::getBaseRate() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

void ReturnToDarkness::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_RETURN_TO_DARKNESS_CRIT_RATE_UP;
    buff.type = BUFF_CRIT_RATE_UP;
    buff.isChar = true;
    buff.value = getCritRateBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void ReturnToDarkness::onWarmerCriticalHit(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(wasActivated) return;

    float roll = RandomGen::getRandomFloat();
    if(roll < getBaseRate())
    {
        character->removeBuffByEnemySourceId(enemy->id, enemy->enemy_id);
        wasActivated = true;
    }
}

void ReturnToDarkness::onAttackEnd(BattleContext& ctx, std::vector<Enemy*>& targetEnemies)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    wasActivated = false;
}