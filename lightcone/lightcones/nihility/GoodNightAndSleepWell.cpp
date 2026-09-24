#include "GoodNightAndSleepWell.h"
#include "../../../character/Character.h"
#include "../../../enemy/Enemy.h"

GoodNightAndSleepWell::GoodNightAndSleepWell(int rank)
{
    id = LIGHTCONE_ID_Good_Night_And_Sleep_Well;
    name = "Good Night and Sleep Well";
    classkey = "GoodNightAndSleepWell";
    this->rank = rank;
    path = PATH_NIHILITY;

    buff.type = BUFF_DMG_ALL_UP;
    buff.value = 0.0f;
}

float GoodNightAndSleepWell::getDmgBoost() const
{
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

void GoodNightAndSleepWell::onEquip(Character* character)
{
    BuffEntry buff = {};
    buff.sourceId = id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_GOOD_NIGHT_AND_SLEEP_WELL_DMG_UP_EXPLAIN;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isChar = true;
    buff.value = getDmgBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void GoodNightAndSleepWell::checkBuff(Character* character, BattleContext& ctx, Enemy* enemy)
{
    buff.stack = std::min(enemy->countDebuffs(ctx), maxStack);
    buff.value = getDmgBoost() * buff.stack;
    character->applyBuffEffect(buff);
}

void GoodNightAndSleepWell::checkBuffEnd(Character* character, BattleContext& ctx, Enemy* enemy)
{
    character->removeBuffEffect(buff);
}

void GoodNightAndSleepWell::onInspectEnemy(Character* character, BattleContext& ctx, Enemy* enemy)
{
    checkBuff(character, ctx, enemy);
}

void GoodNightAndSleepWell::onInspectEnemyEnd(Character* character, BattleContext& ctx, Enemy* enemy)
{
    checkBuffEnd(character, ctx, enemy);
}

void GoodNightAndSleepWell::onDoT(Character* character, BattleContext& ctx, Enemy* enemy)
{
    checkBuff(character, ctx, enemy);
}

void GoodNightAndSleepWell::onDoTEnd(Character* character, BattleContext& ctx, Enemy* enemy)
{
    checkBuffEnd(character, ctx, enemy);
}