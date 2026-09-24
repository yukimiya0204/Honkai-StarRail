#include "DreamsMontage.h"
#include "../../../character/Character.h"

DreamsMontage::DreamsMontage(int rank)
{
    id = LIGHTCONE_ID_Dreams_Montage;
    name = "Dream's Montage";
    classkey = "DreamsMontage";
    this->rank = rank;
    path = PATH_ABUNDANCE;

    ableCount = getAbleCount();
}


float DreamsMontage::getSpdRate() const {
    const float table[] = {0.08f, 0.09f, 0.10f, 0.11f, 0.12f};
    return table[rank - 1];
}

float DreamsMontage::getEP() const {
    const float table[] = {3.0f, 3.5f, 4.0f, 4.5f, 5.0f};
    return table[rank - 1];
}

int DreamsMontage::getAbleCount() const {
    return 2;
}

void DreamsMontage::onEquip(Character* character) 
{
    BuffEntry buff;
    buff.sourceId = this->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_DREAMS_MONTAGE_SPD_UP;
    buff.type = BUFF_SPD_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isSustain = false;
    buff.value = getSpdRate(); 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] 速度アップバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}

void DreamsMontage::onMyTurnStart(Character* character, BattleContext& ctx) {
    ableCount = getAbleCount();
}

void DreamsMontage::onInspectEnemy(Character* character, BattleContext& ctx, Enemy* enemy) {
    if(ableCount <= 0) return;
    
    character->gainEP(getEP());
    ableCount--;
}

