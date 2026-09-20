#include "CollapsingSky.h"
#include "../../../character/Character.h"

CollapsingSky::CollapsingSky(int rank)
{
    id = LIGHTCONE_ID_Collapsing_Sky;
    name = "Collapsing Sky";
    classkey = "CollapsingSky";
    this->rank = rank;
    path = PATH_DESTRUCTION;
    DmgBoost = getDmgBoost();
}

float CollapsingSky::getDmgBoost() const
{
    const float table[] = {0.20f, 0.25f, 0.30f, 0.35f, 0.40f};
    return table[rank - 1];
}

void CollapsingSky::onEquip(Character* character)
{
    BuffEntry basicBuff;
    basicBuff.sourceId = this->id;
    basicBuff.uniqueId = -1; 
    basicBuff.either = BUFF;
    basicBuff.buffId = BUFFID_COLLAPSING_SKY_BASIC_DMG_BOOST;
    basicBuff.type = BUFF_BASIC_DMG_UP;
    basicBuff.isOwnBuff = false;
    basicBuff.isChar = true;
    basicBuff.isSkill = true;
    basicBuff.isSustain = false;
    basicBuff.value = getDmgBoost(); 
    basicBuff.duration = -1; 
    basicBuff.stack = -1; 
    basicBuff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] 通常ダメージブーストバフが適用されました。\n", name.c_str());

    character->addBuff(basicBuff);

    BuffEntry skillBuff;
    skillBuff.sourceId = this->id;
    skillBuff.uniqueId = -1; 
    skillBuff.either = BUFF;
    skillBuff.buffId = BUFFID_COLLAPSING_SKY_SKILL_DMG_BOOST;
    skillBuff.type = BUFF_SKILL_DMG_UP;
    skillBuff.isOwnBuff = false;
    skillBuff.isChar = true;
    skillBuff.isSkill = true;
    skillBuff.isSustain = false;
    skillBuff.value = getDmgBoost(); 
    skillBuff.duration = -1; 
    skillBuff.stack = -1; 
    skillBuff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] スキルダメージブーストバフが適用されました。\n", name.c_str());

    character->addBuff(skillBuff);
}


