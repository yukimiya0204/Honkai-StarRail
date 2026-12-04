#include "GoodNightAndSleepWell.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"

GoodNightAndSleepWell::GoodNightAndSleepWell(int rank)
{
    id = lightcone_ID_Good_Night_And_Sleep_Well;
    name = "Good Night and Sleep Well";
    classkey = "GoodNightAndSleepWell";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_NIHILITY;

    buff.type = BUFF_ALL_DMG_UP;
    buff.value = 0.0f;
}



void GoodNightAndSleepWell::onEquip(CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_GOOD_NIGHT_AND_SLEEP_WELL_DMG_UP_EXPLAIN;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isChar = true;
    buff.value = mTable.getDmgBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void GoodNightAndSleepWell::checkBuff(Enemy* enemy)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    buff.stack = std::min(enemy->countDebuffs(), maxStack);
    buff.value = mTable.getDmgBoostTables() * buff.stack;
    character->applyBuffEffect(buff);
}

void GoodNightAndSleepWell::checkBuffEnd(Enemy* enemy)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    character->removeBuffEffect(buff);
}

void GoodNightAndSleepWell::onInspectEnemy(Enemy* enemy, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    checkBuff(enemy);
}

void GoodNightAndSleepWell::onInspectEnemyEnd(Enemy* enemy, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    checkBuffEnd(enemy);
}

void GoodNightAndSleepWell::onDoT(Enemy* enemy, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    checkBuff(enemy);
}

void GoodNightAndSleepWell::onDoTEnd(Enemy* enemy, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    checkBuffEnd(enemy);
}