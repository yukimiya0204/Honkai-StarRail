#include "Sagacity.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

Sagacity::Sagacity(int rank)
{
    id = LIGHTCONE_ID_Sagacity;
    name = "Sagacity";
    classkey = "Sagacity";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ERUDITION;
}



void Sagacity::onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_SAGACITY_ULT_ATK_BOOST; // Replace with the correct buff ID if needed
    buff.type = BUFF_ATK_UP;
    buff.isOwnBuff = true;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getUltAtkBoostTables(); 
    buff.duration = 2; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_TURN; 
    printf("[%s] 必殺技攻撃力ブーストバフが適用されました。\n", name.c_str());

    character->removeBuffByBuffId(BUFFID_SAGACITY_ULT_ATK_BOOST);
    character->addBuff(buff);
}
