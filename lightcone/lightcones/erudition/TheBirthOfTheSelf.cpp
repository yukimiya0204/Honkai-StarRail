#include "TheBirthOfTheSelf.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"

TheBirthOfTheSelf::TheBirthOfTheSelf(int rank)
{
    id = lightcone_ID_The_Birth_Of_The_Self;
    name = "The Birth of the Self";
    classkey = "TheBirthOfTheSelf";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ERUDITION;

    isActivated = false;
}



void TheBirthOfTheSelf::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_THE_BIRTH_OF_THE_SELF_FOLLOW_DMG_UP;
    buff.type = BUFF_FOLLOW_DMG_UP;
    buff.isChar = true;
    buff.value = mTable.getFollowDmgBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    character->addBuff(buff);
}

void TheBirthOfTheSelf::onWarmerInspectEnemy(BattleContext& ctx , Enemy* enemy, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if (enemy->status.CurrentHp * 2 > enemy->status.MaxHp) return;  

    if (!isActivated) {
        character->status.follow_DMG_Boost += mTable.getFollowDmgBoostTables();
        isActivated = true;
    }
}

void TheBirthOfTheSelf::onWarmerInspectEnemyEnd(BattleContext& ctx , Enemy*, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if (isActivated) {
        character->status.follow_DMG_Boost -= mTable.getFollowDmgBoostTables();
        isActivated = false;
    }
}