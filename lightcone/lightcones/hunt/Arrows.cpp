#include <cstdio>

#include "Arrows.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\loader\JsonLoader.h"
#include "..\..\..\battle\BattleContext.h"


Arrows::Arrows(int rank) {
    id = lightcone_ID_Arrows;
    name       = "";
    classkey   = "Arrows";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path       = PATH_THEHUNT;

    
}

// 重畳数に応じたブースト値（1〜5段階）



void Arrows::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_ARROWS_CRIPRATE_UP;
    buff.type = BUFF_CRIT_RATE_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getCritRateTables(); 
    buff.duration = 3; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN; 
    printf("[%s] クリティカル率アップバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}