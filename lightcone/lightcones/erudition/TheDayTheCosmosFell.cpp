#include "TheDayTheCosmosFell.h"
#include "../../../character/Character.h"
#include "../../../enemy/Enemy.h"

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

bool TheDayTheCosmosFell::hasMatchingWeakness(Character* character, Enemy* enemy) const
{
    for (int index = 0; index < enemy->weakCount; ++index) {
        if (enemy->weakList[index] == character->element) return true;
    }
    return false;
}

void TheDayTheCosmosFell::onEquip(Character* character)
{
    BuffEntry buff = {};
    buff.sourceId = id;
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

void TheDayTheCosmosFell::onAttackEnd(Character* character, BattleContext&, std::vector<Enemy*>& targetEnemies)
{
    int matchingWeaknessCount = 0;
    for (Enemy* enemy : targetEnemies) {
        if (hasMatchingWeakness(character, enemy)) matchingWeaknessCount++;
    }
    if (matchingWeaknessCount < 2) return;

    BuffEntry buff = {};
    buff.sourceId = id;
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