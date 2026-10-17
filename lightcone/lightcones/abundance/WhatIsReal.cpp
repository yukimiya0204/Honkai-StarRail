#include "WhatIsReal.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h" 
#include "..\..\..\battle\BattleLog.h"

WhatIsReal::WhatIsReal(int rank)
{
    id = LIGHTCONE_ID_What_Is_Real;
    name = "What Is Real?";
    classkey = "WhatIsReal";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ABUNDANCE;
}







void WhatIsReal::onEquip(BattleContext& ctx, CharacterID characterId)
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
    breakEffectBuff.value = mTable.getBreakEffectTables();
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
    healValueBuff.value = character->status.MaxHp * mTable.getHealRateTables() + mTable.getHealValue();
    healValueBuff.duration = -1;
    healValueBuff.stack = -1;
    healValueBuff.ableCount = -1;
    healValueBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(healValueBuff);


}

void WhatIsReal::onWarmerBasicAttackEnd(BattleContext& ctx , std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    character->heal(static_cast<int>(character->status.MaxHp * mTable.getHealRateTables() + mTable.getHealValue()));
    //ログに追加
    BattleLog::addDamage(
        static_cast<void*>(character),
        static_cast<void*>(character),
        false,
        static_cast<int>(character->status.MaxHp * mTable.getHealRateTables()),
        "CtoC",
        "heal"
    );
}