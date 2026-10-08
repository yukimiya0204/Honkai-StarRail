#include "DreamsMontage.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\enemy\Enemy.h"
#include "..\..\..\battle\BattleContext.h"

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

void DreamsMontage::onEquip(BattleContext& ctx) 
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_DREAMS_MONTAGE_SPD_UP;
    buff.type = BUFF_SPD_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = getSpdRate(); 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] 速度アップバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}

void DreamsMontage::onMyTurnStart(BattleContext& ctx) {
    Character* character = ctx.getCharacterByLightCone(*this);
    ableCount = getAbleCount();
}

void DreamsMontage::onWarmerInspectEnemyEnd(BattleContext& ctx, Enemy* enemy) {
    Character* character = ctx.getCharacterByLightCone(*this);
    if(ableCount <= 0 && enemy->isToughnessBreak()) return;

    character->gainEP(getEP());
    ableCount--;
}

