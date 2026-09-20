#include "Cornucopia.h"
#include "../../../character/Character.h"

Cornucopia::Cornucopia(int rank)
{
    id = LIGHTCONE_ID_Cornucopia;
    name = "Cornucopia";
    classkey = "Cornucopia";
    this->rank = rank;
    path = PATH_ABUNDANCE;
    HealingBoost = getHealingBoost();
}

float Cornucopia::getHealingBoost() const
{
    const float table[] = {0.12f, 0.15f, 0.18f, 0.21f, 0.24f};
    return table[rank - 1];
}

void Cornucopia::onUltimate(Character* character, BattleContext& ctx)
{
    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_CORNOCOPIA_HEALING_BOOST;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isSustain = false;
    buff.value = getHealingBoost(); 
    buff.duration = 3; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN; 
    printf("[%s] 治療量ブーストバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}

