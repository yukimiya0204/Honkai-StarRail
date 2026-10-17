#include "TheGreatCosmicEnterprise.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"

TheGreatCosmicEnterprise::TheGreatCosmicEnterprise(int rank)
{
    id = lightcone_ID_The_Great_Cosmic_Enterprise;
    name = "The Great Cosmic Enterprise";
    classkey = "TheGreatCosmicEnterprise";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ERUDITION;

    allDmgBuff.type = BUFF_ALL_DMG_UP;
}






void TheGreatCosmicEnterprise::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_THE_GREAT_COSMIC_ENTERPRISE_ATK_UP;
    buff.type = BUFF_ATK_UP;
    buff.isChar = true;
    buff.value = mTable.getAtkBoostTables();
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
    buff2.value = mTable.getAllDmgBoostTables();
    buff2.duration = -1;
    buff2.stack = -1;
    buff2.ableCount = -1;
    buff2.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff2);
}

void TheGreatCosmicEnterprise::onInspectEnemy(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    allDmgBuff.stack = enemy->weakCount;
    allDmgBuff.value = allDmgBuff.stack * mTable.getAllDmgBoostTables();
    character->applyBuffEffect(allDmgBuff);
}

void TheGreatCosmicEnterprise::onInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    character->removeBuffEffect(allDmgBuff);
}   