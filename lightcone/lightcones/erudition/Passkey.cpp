#include "Passkey.h"
#include "../../../character/Character.h"

Passkey::Passkey(int rank)
{
    id = LIGHTCONE_ID_Passkey;
    name = "Passkey";
    classkey = "Passkey";
    this->rank = rank;
    path = PATH_ERUDITION;
}

float Passkey::getEP() const
{
    const float table[] = {8.0f, 9.0f, 10.0f, 11.0f, 12.0f};
    return table[rank - 1];
}

void Passkey::onEquip(Character* character)
{
    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_PASSKEY_EP_BOOST;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isSustain = false;
    buff.value = getEP(); 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] 必殺技ダメージブーストバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}

void Passkey::onSkillEnd(Character* character, BattleContext&, std::vector<Enemy*>&)
{
    character->gainEP(getEP());
}

