#include "DataBank.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

DataBank::DataBank(int rank)
{
    id = LIGHTCONE_ID_Data_Bank;
    name = "Data Bank";
    classkey = "DataBank";
    this->rank = rank;
    path = PATH_ERUDITION;
}

float DataBank::getUltDmgBoost() const
{
    const float table[] = {0.28f, 0.35f, 0.42f, 0.49f, 0.56f};
    return table[rank - 1];
}

void DataBank::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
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
    buff.value = getUltDmgBoost(); 
    buff.duration = -1; 
    buff.stack = -1; 
    buff.durationType = DURATION_TYPE_FOREVER; 
    printf("[%s] 必殺技ダメージブーストバフが適用されました。\n", name.c_str());

    character->addBuff(buff);
}
