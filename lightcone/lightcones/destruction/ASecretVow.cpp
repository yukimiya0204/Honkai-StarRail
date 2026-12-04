#include "ASecretVow.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"

ASecretVow::ASecretVow(int rank)
: conditionalDmgApplied(false)
{
    id = lightcone_ID_A_Secret_Vow;
    name = "A Secret Vow";
    classkey = "ASecretVow";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_DESTRUCTION;

    dmgAllBuff.type = BUFF_ALL_DMG_UP;
    dmgAllBuff.value = mTable.getDmgBoostTables();
}



bool ASecretVow::isTargetHpHigher(Enemy* enemy) const
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    return enemy->status.CurrentHp * character->status.MaxHp >=
        character->status.CurrentHp * enemy->status.MaxHp;
}

void ASecretVow::onEquip(CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_A_SECRET_VOW_DMG_UP;
    buff.type = BUFF_ALL_DMG_UP;
    buff.isChar = true;
    buff.value = mTable.getDmgBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);

    BuffEntry dmgBuff = buff;
    dmgBuff.buffId = BUFFID_A_SECRET_VOW_CONDITIONAL_DMG_UP_EXPLAIN;
    character->addBuff(dmgBuff);
    
}

void ASecretVow::onInspectEnemy(Enemy* enemy, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    if (!isTargetHpHigher(enemy)) return;

    character->applyBuffEffect(dmgAllBuff);
    conditionalDmgApplied = true;
}

void ASecretVow::onInspectEnemyEnd(Enemy*, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    if (conditionalDmgApplied) {
        character->removeBuffEffect(dmgAllBuff);
        conditionalDmgApplied = false;
    }
}