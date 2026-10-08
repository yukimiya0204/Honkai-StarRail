#include "Fermata.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"

Fermata::Fermata(int rank)
{
    id = LIGHTCONE_ID_Fermata;
    name = "Fermata";
    classkey = "Fermata";
    this->rank = rank;
    path = PATH_NIHILITY;

    buff.type = BUFF_ALL_DMG_UP;
    buff.value = getDmgBoost();

}

float Fermata::getBreakEffectBoost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

float Fermata::getDmgBoost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

void Fermata::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry breakEffectBuff = {};
    breakEffectBuff.sourceId = character->id;
    breakEffectBuff.uniqueId = -1;
    breakEffectBuff.either = BUFF;
    breakEffectBuff.buffId = BUFFID_FERMATA_BREAK_EFFECT_UP;
    breakEffectBuff.type = BUFF_BREAK_EFFECT_UP;
    breakEffectBuff.isChar = true;
    breakEffectBuff.value = getBreakEffectBoost();
    breakEffectBuff.duration = -1;
    breakEffectBuff.stack = -1;
    breakEffectBuff.ableCount = -1;
    breakEffectBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(breakEffectBuff);

    BuffEntry dmgBuff = breakEffectBuff;
    dmgBuff.buffId = BUFFID_FERMATA_DMG_UP_EXPLAIN;
    dmgBuff.value = getDmgBoost();
    character->addBuff(dmgBuff);
}

void Fermata::checkBuff(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(enemy->isDebuffActive(DEBUFF_SHOCK) || enemy->isDebuffActive(DEBUFF_WINDSHEAR))
    {
        character->applyBuffEffect(buff);
        isActivated = true;
    }
}

void Fermata::checkBuffEnd(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(isActivated)
    {
        character->removeBuffEffect(buff);
        isActivated = false;
    }
}

void Fermata::onDoT(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    checkBuff(ctx, enemy);
}

void Fermata::onDoTEnd(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    checkBuffEnd(ctx, enemy);
}

void Fermata::onInspectEnemy(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    checkBuff(ctx, enemy);
}

void Fermata::onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    checkBuffEnd(ctx, enemy);
}