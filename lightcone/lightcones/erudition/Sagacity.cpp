#include "Sagacity.h"
#include "../../../character/Character.h"

Sagacity::Sagacity(int rank)
{
    id = LIGHTCONE_ID_Sagacity;
    name = "Sagacity";
    classkey = "Sagacity";
    this->rank = rank;
    path = PATH_ERUDITION;
}

float Sagacity::getUltAtkBoost() const
{
    const float table[] = {0.24f, 0.30f, 0.36f, 0.42f, 0.48f};
    return table[rank - 1];
}

void Sagacity::onUltimate(Character* character, BattleContext& ctx, std::vector<Enemy*>&)
{
    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_SAGACITY_ULT_ATK_BOOST; // Replace with the correct buff ID if needed
    buff.type = BUFF_ATK_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isSustain = false;
    buff.value = getUltAtkBoost(); 
    buff.duration = 2; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN; 
    printf("[%s] 必殺技攻撃力ブーストバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}
