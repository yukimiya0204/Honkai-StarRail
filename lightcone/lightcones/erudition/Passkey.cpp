#include "Passkey.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

Passkey::Passkey(int rank)
{
    id = lightcone_ID_Passkey;
    name = "Passkey";
    classkey = "Passkey";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ERUDITION;
}



void Passkey::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_PASSKEY_EP_BOOST;
    buff.type = BUFF_DEBUFF_MAX;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getEPTables(); 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] 必殺技ダメージブーストバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}

void Passkey::onWarmerSkillEnd(BattleContext& ctx , std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(wasActivated) character->gainEP(mTable.getEPTables());
}

void Passkey::onMyTurnStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    wasActivated = false;
}

