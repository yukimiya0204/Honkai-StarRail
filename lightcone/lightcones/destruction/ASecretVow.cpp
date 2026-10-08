#include "ASecretVow.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"

ASecretVow::ASecretVow(int rank)
: conditionalDmgApplied(false)
{
    id = LIGHTCONE_ID_A_Secret_Vow;
    name = "A Secret Vow";
    classkey = "ASecretVow";
    this->rank = rank;
    path = PATH_DESTRUCTION;

    dmgAllBuff.type = BUFF_ALL_DMG_UP;
    dmgAllBuff.value = getDmgBoost();
}

float ASecretVow::getDmgBoost() const
{
    const float table[] = {0.20f, 0.25f, 0.30f, 0.35f, 0.40f};
    return table[rank - 1];
}

bool ASecretVow::isTargetHpHigher(BattleContext& ctx, Enemy* enemy) const
{
    Character* character = ctx.getCharacterByLightCone(*this);
    return enemy->status.CurrentHp * character->status.MaxHp >=
        character->status.CurrentHp * enemy->status.MaxHp;
}

void ASecretVow::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_A_SECRET_VOW_DMG_UP;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isChar = true;
    buff.value = getDmgBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);

    BuffEntry dmgBuff = buff;
    dmgBuff.buffId = BUFFID_A_SECRET_VOW_CONDITIONAL_DMG_UP_EXPLAIN;
    character->addBuff(dmgBuff);
    
}

void ASecretVow::onInspectEnemy(BattleContext& ctx , Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if (!isTargetHpHigher(ctx, enemy)) return;

    character->applyBuffEffect(dmgAllBuff);
    conditionalDmgApplied = true;
}

void ASecretVow::onInspectEnemyEnd(BattleContext& ctx , Enemy*)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if (conditionalDmgApplied) {
        character->removeBuffEffect(dmgAllBuff);
        conditionalDmgApplied = false;
    }
}