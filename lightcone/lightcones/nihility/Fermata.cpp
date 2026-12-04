#include "Fermata.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"

Fermata::Fermata(int rank)
{
    id = lightcone_ID_Fermata;
    name = "Fermata";
    classkey = "Fermata";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_NIHILITY;

    buff.type = BUFF_ALL_DMG_UP;
    buff.value = mTable.getDmgBoostTables();

}


void Fermata::onEquip(CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    BuffEntry breakEffectBuff = {};
    breakEffectBuff.sourceId = character->id;
    breakEffectBuff.uniqueId = -1;
    breakEffectBuff.either = BUFF;
    breakEffectBuff.buffId = BUFFID_FERMATA_BREAK_EFFECT_UP;
    breakEffectBuff.type = BUFF_BREAK_EFFECT_UP;
    breakEffectBuff.isChar = true;
    breakEffectBuff.value = mTable.getBreakEffectBoostTables();
    breakEffectBuff.duration = -1;
    breakEffectBuff.stack = -1;
    breakEffectBuff.ableCount = -1;
    breakEffectBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(breakEffectBuff);

    BuffEntry dmgBuff = breakEffectBuff;
    dmgBuff.buffId = BUFFID_FERMATA_DMG_UP_EXPLAIN;
    dmgBuff.type = BUFF_DEBUFF_MAX;
    dmgBuff.value = mTable.getDmgBoostTables();
    character->addBuff(dmgBuff);
}

void Fermata::checkBuff(Enemy* enemy)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    if(enemy->isBuffTypeActive(DEBUFF_SHOCK) || enemy->isBuffTypeActive(DEBUFF_WINDSHEAR))
    {
        character->applyBuffEffect(buff);
        isActivated = true;
    }
}

void Fermata::checkBuffEnd(Enemy* enemy)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    if(isActivated)
    {
        character->removeBuffEffect(buff);
        isActivated = false;
    }
}

void Fermata::onDoT(Enemy* enemy, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    checkBuff(enemy);
}

void Fermata::onDoTEnd(Enemy* enemy, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    checkBuffEnd(enemy);
}

void Fermata::onInspectEnemy(Enemy* enemy, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    checkBuff(enemy);
}

void Fermata::onInspectEnemyEnd(Enemy* enemy, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    checkBuffEnd(enemy);
}