#include "NowhereToRun.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\battle\BattleLog.h"
#include "..\..\..\battle\BattleContext.h"

NowhereToRun::NowhereToRun(int rank)
{
    id = LIGHTCONE_ID_Nowhere_To_Run;
    name = "Nowhere to Run";
    classkey = "NowhereToRun";
    this->rank = rank;
    path = PATH_DESTRUCTION;
}

float NowhereToRun::getAtkBoost() const
{
    const float table[] = {0.24f, 0.30f, 0.36f, 0.42f, 0.48f};
    return table[rank - 1];
}

float NowhereToRun::getHealMultiplier() const
{
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

void NowhereToRun::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_NOWHERE_TO_RUN_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = getAtkBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);

    BuffEntry healBuff;
    healBuff.sourceId = character->id;
    healBuff.uniqueId = -1;
    healBuff.either = BUFF;
    healBuff.buffId = BUFFID_NOWHERE_TO_RUN_HEAL_UP;
    healBuff.type = BUFF_DEBUFF_MAX;
    healBuff.isOwnBuff = false;
    healBuff.isChar = true;
    healBuff.isSkill = true;
    healBuff.isDoT = false;
    healBuff.value = getHealMultiplier();
    healBuff.duration = -1;
    healBuff.stack = -1;
    healBuff.ableCount = -1;
    healBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(healBuff);
}

void NowhereToRun::onWarmerKill(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    float healAmount = character->status.RealAtk * getHealMultiplier();
    character->heal(static_cast<int>(healAmount));
    //ログに記録
    BattleLog::addDamage
    (
        character->status.MaxHp, character->status.CurrentHp,
        character->status.MaxToughness, character->status.Toughness,
        character->status.MaxEP, character->status.CurrentEP,
        character->status.MaxShield, character->status.Shield,
        character->status.MaxHp, character->status.CurrentHp,
        character->status.MaxToughness, character->status.Toughness,
        character->status.MaxEP, character->status.CurrentEP,
        character->status.MaxShield, character->status.Shield,
        this->name, character->name, static_cast<int>(healAmount), false,
        "CtoC",
        "heal_total"
    );
}