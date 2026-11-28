#include "Loop.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\character\Character.h"

Loop::Loop(int rank)
    : inspectBoosted(false)
{
    id = lightcone_ID_Loop;
    name = "Loop";
    classkey = "Loop";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_NIHILITY;

    buff.type = BUFF_ALL_ELEMENT_DMG_UP;
    buff.value = mTable.getDamageBoostTables();
}



void Loop::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_LOOP_DMG_ALL_UP;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = false;
    buff.isDoT = false;
    buff.value = mTable.getDamageBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    character->addBuff(buff);
}

void Loop::onInspectEnemy(BattleContext& ctx, Enemy* target, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(target == nullptr) return;
    if(target->isBuffTypeActive(DEBUFF_SPD_DOWN))
    {
       character->applyBuffEffect(buff);
       inspectBoosted = true;
    }
        
}

void Loop::onInspectEnemyEnd(BattleContext& ctx, Enemy* target, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(target == nullptr) return;
    if(inspectBoosted)
    {
        character->removeBuffEffect(buff);
        inspectBoosted = false;
    }
}

