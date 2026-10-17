#include "DreamsMontage.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\enemy\Enemy.h"

DreamsMontage::DreamsMontage(int rank)
{
    id = lightcone_ID_Dreams_Montage;
    name = "Dream's Montage";
    classkey = "DreamsMontage";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ABUNDANCE;

}








void DreamsMontage::onEquip(BattleContext& ctx, CharacterID characterId) 
{
    Character* character = ctx.getCharacterBylightcone(*this);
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
    buff.value = mTable.getSpdRateTables(); 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] 速度アップバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}

void DreamsMontage::onMyTurnStart(BattleContext& ctx, CharacterID characterId) {
    Character* character = ctx.getCharacterBylightcone(*this);
    mTable.getAbleCountState() = mTable.getAbleCount();
}

void DreamsMontage::onWarmerInspectEnemyEnd(BattleContext& ctx, Enemy* enemy, CharacterID characterId) {
    Character* character = ctx.getCharacterBylightcone(*this);
    if(mTable.getAbleCountState() <= 0 && enemy->isToughnessBreak()) return;

    character->gainEP(mTable.getEPTables());
    mTable.getAbleCountState()--;
}

