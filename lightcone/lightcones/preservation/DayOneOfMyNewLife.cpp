#include "DayOneOfMyNewLife.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

DayOneOfMyNewLife::DayOneOfMyNewLife(int rank)
{
    id = lightcone_ID_Day_One_Of_My_New_Life;
    name = "Day One of My New Life";
    classkey = "DayOneOfMyNewLife";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_PRESERVATION;

}





void DayOneOfMyNewLife::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_DAY_ONE_OF_MY_NEW_LIFE_DEF_UP;
    buff.type = BUFF_DEF_UP;
    buff.isChar = true;
    buff.value = mTable.getDefBoostTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    
    character->addBuff(buff);
}

void DayOneOfMyNewLife::onBattleStart(BattleContext& ctx, CharacterID characterId) 
{
    Character* character = ctx.getCharacterBylightcone(*this);
    std::vector<Character*>& party = ctx.getParty();
    
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_DAY_ONE_OF_MY_NEW_LIFE_ELEMENT_RES_UP;
    buff.type = BUFF_ALL_ELEMENT_RES_UP;
    buff.isChar = true;
    buff.value = mTable.getElementResTables();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    bool alreadyHasBuff = std::any_of(party.begin(), party.end(), [&](Character* ally) {
        return ally->isBuffIdActive(BUFFID_DAY_ONE_OF_MY_NEW_LIFE_ELEMENT_RES_UP);
    });

    if(!alreadyHasBuff) 
    {
        for(Character* ally : party)    ally->addBuff(buff);
    }
}
