#include "TheDayTheCosmosFell.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"

TheDayTheCosmosFell::TheDayTheCosmosFell(int rank)
{
    id = LIGHTCONE_ID_The_Day_The_Cosmos_Fell;
    name = "The Day The Cosmos Fell";
    classkey = "TheDayTheCosmosFell";
    this->rank = rank;
    path = PATH_ERUDITION;
}

float TheDayTheCosmosFell::getAtkBoost() const
{
    const float table[] = {0.16f, 0.18f, 0.20f, 0.22f, 0.24f};
    return table[rank - 1];
}

float TheDayTheCosmosFell::getCritDmgBoost() const
{
    const float table[] = {0.20f, 0.25f, 0.30f, 0.35f, 0.40f};
    return table[rank - 1];
}

bool TheDayTheCosmosFell::hasMatchingWeakness(BattleContext& ctx, Enemy* enemy) const
{
    Character* character = ctx.getCharacterByLightCone(*this);
    for (int index = 0; index < enemy->weakCount; ++index) {
        if (enemy->weakList[index] == character->element) return true;
    }
    return false;
}

void TheDayTheCosmosFell::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_THE_DAY_THE_COSMOS_FELL_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = getAtkBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void TheDayTheCosmosFell::onWarmerAttackEnd(BattleContext& ctx , std::vector<Enemy*>& targetEnemies)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    int matchingWeaknessCount = 0;
    for (Enemy* enemy : targetEnemies) {
        if (hasMatchingWeakness(ctx, enemy)) matchingWeaknessCount++;
    }
    if (matchingWeaknessCount < 2) return;

    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_THE_DAY_THE_COSMOS_FELL_CRIT_DMG_UP;
    buff.type = BUFF_CRIT_DMG_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.value = getCritDmgBoost();
    buff.duration = 2;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;
    character->removeBuffByBuffId(BUFFID_THE_DAY_THE_COSMOS_FELL_CRIT_DMG_UP);
    character->addBuff(buff);
}