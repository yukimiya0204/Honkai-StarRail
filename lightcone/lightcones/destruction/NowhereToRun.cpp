#include "NowhereToRun.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleLog.h"

NowhereToRun::NowhereToRun(int rank)
{
    id = lightcone_ID_Nowhere_To_Run;
    name = "Nowhere to Run";
    classkey = "NowhereToRun";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_DESTRUCTION;
}





void NowhereToRun::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
    buff.value = mTable.getAtkBoostTables();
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
    healBuff.value = mTable.getHealMultiplierTables();
    healBuff.duration = -1;
    healBuff.stack = -1;
    healBuff.ableCount = -1;
    healBuff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(healBuff);
}

void NowhereToRun::onWarmerKill(BattleContext& ctx, std::vector<Enemy*>& targetEnemies, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    float healAmount = character->status.realAtk * mTable.getHealMultiplierTables();
    character->heal(static_cast<int>(healAmount));
    //ログに記録
    BattleLog::addDamage(
        static_cast<void*>(character),
        static_cast<void*>(character),
        false,
        static_cast<int>(healAmount),
        "CtoC",
        "heal_total"
    );
}