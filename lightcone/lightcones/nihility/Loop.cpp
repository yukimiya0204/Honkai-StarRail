#include "Loop.h"
#include "../../../enemy/Enemy.h"
#include "../../../character/Character.h"

Loop::Loop(int rank)
    : InspectBoosted(false)
{
    id = LIGHTCONE_ID_Loop;
    name = "Loop";
    classkey = "Loop";
    this->rank = rank;
    path = PATH_NIHILITY;

    buff.type = BUFF_ELEMENT_DMG_ALL_UP;
    buff.value = getDamageBoost();
}

float Loop::getDamageBoost() const
{
    const float table[] = {0.20f, 0.25f, 0.30f, 0.35f, 0.40f};
    return table[rank - 1];
}

void Loop::onEquip(Character* character)
{
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_LOOP_DMG_ALL_UP;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = false;
    buff.isSustain = false;
    buff.value = getDamageBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    character->addBuff(buff);
}

void Loop::onInspectEnemy(Character* character, BattleContext& ctx, Enemy* target)
{
    if(target == nullptr) return;
    if(target->isDebuffActive(DEBUFF_SPD_DOWN))
    {
       character->applyBuffEffect(buff);
       InspectBoosted = true;
    }
        
}

void Loop::onInspectEnemyEnd(Character* character, BattleContext& ctx, Enemy* target)
{
    if(target == nullptr) return;
    if(InspectBoosted)
    {
        character->removeBuffEffect(buff);
        InspectBoosted = false;
    }
}

