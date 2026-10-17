#include "DataBank.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

DataBank::DataBank(int rank)
{
    id = lightcone_ID_Data_Bank;
    name = "Data Bank";
    classkey = "DataBank";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ERUDITION;
}



void DataBank::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1; 
    buff.either = BUFF;
    buff.buffId = BUFFID_DATA_BANK_ULT_DMG_BOOST;
    buff.type = BUFF_ULT_DMG_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = true;
    buff.isDoT = false;
    buff.value = mTable.getUltDmgBoostTables(); 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] 必殺技ダメージブーストバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}
