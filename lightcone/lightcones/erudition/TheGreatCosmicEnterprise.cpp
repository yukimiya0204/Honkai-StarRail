#include "TheGreatCosmicEnterprise.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"

TheGreatCosmicEnterprise::TheGreatCosmicEnterprise(int rank)
{
    id = LIGHTCONE_ID_The_Great_Cosmic_Enterprise;
    name = "The Great Cosmic Enterprise";
    classkey = "TheGreatCosmicEnterprise";
    this->rank = rank;
    path = PATH_ERUDITION;

    allDmgBuff.type = BUFF_ALL_DMG_UP;
    maxStack = 7;
}

float TheGreatCosmicEnterprise::getAtkBoost() const
{
    const float table[] = {0.08f, 0.10f, 0.12f, 0.14f, 0.16f};
    return table[rank - 1];
}

float TheGreatCosmicEnterprise::getAllDmgBoost() const
{
    const float table[] = {0.04f, 0.05f, 0.06f, 0.07f, 0.08f};
    return table[rank - 1];
}


void TheGreatCosmicEnterprise::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_THE_GREAT_COSMIC_ENTERPRISE_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = getAtkBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);

    BuffEntry buff2 = {};
    buff2.sourceId = character->id;
    buff2.uniqueId = -1;
    buff2.either = BUFF;
    buff2.buffId = BUFFID_THE_GREAT_COSMIC_ENTERPRISE_ALL_DMG_UP;
    buff2.type = BUFF_DEBUFF_MAX;
    buff2.isChar = true;
    buff2.value = getAllDmgBoost();
    buff2.duration = -1;
    buff2.stack = -1;
    buff2.ableCount = -1;
    buff2.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff2);
}

void TheGreatCosmicEnterprise::onInspectEnemy(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    allDmgBuff.stack = enemy->weakCount;
    allDmgBuff.value = allDmgBuff.stack * getAllDmgBoost();
    character->applyBuffEffect(allDmgBuff);
}

void TheGreatCosmicEnterprise::onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    character->removeBuffEffect(allDmgBuff);
}   