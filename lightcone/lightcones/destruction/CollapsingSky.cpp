#include "CollapsingSky.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

CollapsingSky::CollapsingSky(int rank)
{
    id = lightcone_ID_Collapsing_Sky;
    name = "Collapsing Sky";
    classkey = "CollapsingSky";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_DESTRUCTION;
}



void CollapsingSky::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry basicBuff;
    basicBuff.sourceId = character->id;
    basicBuff.uniqueId = -1; 
    basicBuff.either = BUFF;
    basicBuff.buffId = BUFFID_COLLAPSING_SKY_BASIC_DMG_BOOST;
    basicBuff.type = BUFF_BASIC_DMG_UP;
    basicBuff.isOwnBuff = false;
    basicBuff.isChar = true;
    basicBuff.isSkill = true;
    basicBuff.isDoT = false;
    basicBuff.value = mTable.getDmgBoostTables(); 
    basicBuff.duration = -1; 
    basicBuff.stack = -1; 
    basicBuff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] 通常ダメージブーストバフが適用されました。\n", name.c_str());

    character->addBuff(basicBuff);

    BuffEntry skillBuff;
    skillBuff.sourceId = character->id;
    skillBuff.uniqueId = -1; 
    skillBuff.either = BUFF;
    skillBuff.buffId = BUFFID_COLLAPSING_SKY_SKILL_DMG_BOOST;
    skillBuff.type = BUFF_SKILL_DMG_UP;
    skillBuff.isOwnBuff = false;
    skillBuff.isChar = true;
    skillBuff.isSkill = true;
    skillBuff.isDoT = false;
    skillBuff.value = mTable.getDmgBoostTables(); 
    skillBuff.duration = -1; 
    skillBuff.stack = -1; 
    skillBuff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] スキルダメージブーストバフが適用されました。\n", name.c_str());

    character->addBuff(skillBuff);
}


