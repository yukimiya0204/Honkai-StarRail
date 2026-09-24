#include "ASecretVow.h"
#include "../../../character/Character.h"
#include "../../../enemy/Enemy.h"

ASecretVow::ASecretVow(int rank)
: conditionalDmgApplied(false)
{
    id = LIGHTCONE_ID_A_Secret_Vow;
    name = "A Secret Vow";
    classkey = "ASecretVow";
    this->rank = rank;
    path = PATH_DESTRUCTION;

    dmgAllBuff.type = BUFF_DMG_ALL_UP;
    dmgAllBuff.value = getDmgBoost();
}

float ASecretVow::getDmgBoost() const
{
    const float table[] = {0.20f, 0.25f, 0.30f, 0.35f, 0.40f};
    return table[rank - 1];
}

bool ASecretVow::isTargetHpHigher(Character* character, Enemy* enemy) const
{
    return enemy->status.CurrentHp * character->status.MaxHp >=
        character->status.CurrentHp * enemy->status.MaxHp;
}

void ASecretVow::onEquip(Character* character)
{
    BuffEntry buff;
    buff.sourceId = id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_A_SECRET_VOW_DMG_UP;
    buff.type = BUFF_DMG_ALL_UP;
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

void ASecretVow::onInspectEnemy(Character* character, BattleContext&, Enemy* enemy)
{
    if (!isTargetHpHigher(character, enemy)) return;

    character->applyBuffEffect(dmgAllBuff);
    conditionalDmgApplied = true;
}

void ASecretVow::onInspectEnemyEnd(Character* character, BattleContext&, Enemy*)
{
    if (conditionalDmgApplied) {
        character->removeBuffEffect(dmgAllBuff);
        conditionalDmgApplied = false;
    }
}