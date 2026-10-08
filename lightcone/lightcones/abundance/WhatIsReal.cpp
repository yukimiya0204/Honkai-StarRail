#include "WhatIsReal.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h" 
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\battle\BattleLog.h"
#include "..\..\..\battle\BattleContext.h"

WhatIsReal::WhatIsReal(int rank)
{
    id = LIGHTCONE_ID_What_Is_Real;
    name = "What Is Real?";
    classkey = "WhatIsReal";
    this->rank = rank;
    path = PATH_ABUNDANCE;
}

float WhatIsReal::getBreakEffect() const
{
    const float table[] = {0.24f, 0.30f, 0.36f, 0.42f, 0.48f};
    return table[rank - 1];
}

float WhatIsReal::getHealRate() const
{
    const float table[] = {0.02f, 0.025f, 0.03f, 0.035f, 0.04f};
    return table[rank - 1];
}

float WhatIsReal::getHealValue() const
{
    return 800.0f;
}

void WhatIsReal::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry breakEffectBuff;
    breakEffectBuff.sourceId = character->id;
    breakEffectBuff.uniqueId = -1;
    breakEffectBuff.either = BUFF;
    breakEffectBuff.buffId = BUFFID_WHAT_IS_REAL_BREAK_EFFECT_UP;
    breakEffectBuff.type = BUFF_BREAK_EFFECT_UP;
    breakEffectBuff.isOwnBuff = false;
    breakEffectBuff.isChar = true;
    breakEffectBuff.isSkill = true;
    breakEffectBuff.isDoT = false;
    breakEffectBuff.value = getBreakEffect();
    breakEffectBuff.duration = -1;
    breakEffectBuff.stack = -1;
    breakEffectBuff.ableCount = -1;
    breakEffectBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(breakEffectBuff);

    BuffEntry healValueBuff;
    healValueBuff.sourceId = character->id;
    healValueBuff.uniqueId = -1;
    healValueBuff.either = BUFF;
    healValueBuff.buffId = BUFFID_WHAT_IS_REAL_HEAL;
    healValueBuff.type = BUFF_DEBUFF_MAX;
    healValueBuff.isOwnBuff = false;
    healValueBuff.isChar = true;
    healValueBuff.isSkill = true;
    healValueBuff.isDoT = false;
    healValueBuff.value = character->status.MaxHp * getHealRate() + getHealValue();
    healValueBuff.duration = -1;
    healValueBuff.stack = -1;
    healValueBuff.ableCount = -1;
    healValueBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(healValueBuff);


}

void WhatIsReal::onWarmerBasicAttackEnd(BattleContext& ctx , std::vector<Enemy*>&)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    character->heal(static_cast<int>(character->status.MaxHp * getHealRate() + getHealValue()));
    //ログに追加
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
        this->name, character->name, static_cast<int>(character->status.MaxHp * getHealRate()), false,
        "CtoC",
        "heal"
    );
}