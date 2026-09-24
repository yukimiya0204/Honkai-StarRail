#include "WoofWalkTime.h"
#include "../../../character/Character.h"
#include "../../../enemy/Enemy.h"

WoofWalkTime::WoofWalkTime(int rank)
{
    id = LIGHTCONE_ID_Woof_Walk_Time;
    name = "Woof! Walk Time!";
    classkey = "WoofWalkTime";
    this->rank = rank;
    path = PATH_DESTRUCTION;

    dmgAllBuff.value = getDmgBoost();
    dmgAllBuff.type = BUFF_DMG_ALL_UP;
    isDmgBuffActive = false;
}

float WoofWalkTime::getAtkBoost() const
{
    const float table[] = {0.10f, 0.125f, 0.15f, 0.175f, 0.20f};
    return table[rank - 1];
}

float WoofWalkTime::getDmgBoost() const
{
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    return table[rank - 1];
}

void WoofWalkTime::onEquip(Character* character)
{
    BuffEntry buff = {};
    buff.sourceId = id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_WOOF_WALK_TIME_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = getAtkBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void WoofWalkTime::onInspectEnemy(Character* character, BattleContext&, Enemy* enemy)
{
    if (!enemy->isDebuffActive(DEBUFF_BURN) && !enemy->isDebuffActive(DEBUFF_BLEED)) return;

    isDmgBuffActive = true;
    character->applyBuffEffect(dmgAllBuff);
}

void WoofWalkTime::onInspectEnemyEnd(Character* character, BattleContext&, Enemy*)
{
    if (isDmgBuffActive) {
        character->removeBuffEffect(dmgAllBuff);
        isDmgBuffActive = false;
    }
}

void WoofWalkTime::onDoT(Character* character, BattleContext&, Enemy* enemy)
{
    if (!enemy->isDebuffActive(DEBUFF_BURN) && !enemy->isDebuffActive(DEBUFF_BLEED)) return;

    isDmgBuffActive = true;
    character->applyBuffEffect(dmgAllBuff);
}

void WoofWalkTime::onDoTEnd(Character* character, BattleContext&, Enemy* enemy)
{
    if (isDmgBuffActive) {
        character->removeBuffEffect(dmgAllBuff);
        isDmgBuffActive = false;
    }
}