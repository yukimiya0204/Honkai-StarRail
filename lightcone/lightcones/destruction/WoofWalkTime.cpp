#include "WoofWalkTime.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"

WoofWalkTime::WoofWalkTime(int rank)
{
    id = lightcone_ID_Woof_Walk_Time;
    name = "Woof! Walk Time!";
    classkey = "WoofWalkTime";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_DESTRUCTION;

    dmgAllBuff.value = mTable.getDmgBoostTables();
    dmgAllBuff.type = BUFF_ALL_DMG_UP;
    isDmgBuffActive = false;
}





void WoofWalkTime::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_WOOF_WALK_TIME_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = mTable.getAtkBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void WoofWalkTime::onInspectEnemy(BattleContext& ctx , Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if (!enemy->isBuffTypeActive(DEBUFF_BURN) && !enemy->isBuffTypeActive(DEBUFF_BLEED)) return;

    isDmgBuffActive = true;
    character->applyBuffEffect(dmgAllBuff);
}

void WoofWalkTime::onInspectEnemyEnd(BattleContext& ctx , Enemy*, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if (isDmgBuffActive) {
        character->removeBuffEffect(dmgAllBuff);
        isDmgBuffActive = false;
    }
}

void WoofWalkTime::onDoT(BattleContext& ctx , Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if (!enemy->isBuffTypeActive(DEBUFF_BURN) && !enemy->isBuffTypeActive(DEBUFF_BLEED)) return;

    isDmgBuffActive = true;
    character->applyBuffEffect(dmgAllBuff);
}

void WoofWalkTime::onDoTEnd(BattleContext& ctx , Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if (isDmgBuffActive) {
        character->removeBuffEffect(dmgAllBuff);
        isDmgBuffActive = false;
    }
}