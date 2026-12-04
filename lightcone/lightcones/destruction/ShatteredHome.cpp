#include "ShatteredHome.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

ShatteredHome::ShatteredHome(int rank)
{
    id = lightcone_ID_Shattered_Home;
    name = "Shattered Home";
    classkey = "ShatteredHome";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_DESTRUCTION;

    buff.type = BUFF_ALL_DMG_UP;
    buff.value = mTable.getDmgBoostTables();
}



void ShatteredHome::onEquip(CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_SHATTERED_HOME_DMG_ALL_UP;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = -1;
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] 通常ダメージブーストバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}

void ShatteredHome::onAttack(std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    character->applyBuffEffect(buff);
}

void ShatteredHome::onAttackEnd(std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    character->removeBuffEffect(buff);
}
