#include "DayOneOfMyNewLife.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

DayOneOfMyNewLife::DayOneOfMyNewLife(int rank)
{
    id = LIGHTCONE_ID_Day_One_Of_My_New_Life;
    name = "Day One of My New Life";
    classkey = "DayOneOfMyNewLife";
    this->rank = rank;
    path = PATH_PRESERVATION;

}

float DayOneOfMyNewLife::getDefBoost() const
{
    const float table[] = {0.16f, 0.18f, 0.20f, 0.22f, 0.24f};
    return table[rank - 1];
}

float DayOneOfMyNewLife::getElementRes() const
{
    const float table[] = {0.08f, 0.09f, 0.10f, 0.11f, 0.12f};
    return table[rank - 1];
}

void DayOneOfMyNewLife::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_DAY_ONE_OF_MY_NEW_LIFE_DEF_UP;
    buff.type = BUFF_DEF_UP;
    buff.isChar = true;
    buff.value = getDefBoost();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;
    
    character->addBuff(buff);
}

void DayOneOfMyNewLife::onBattleStart(BattleContext& ctx) 
{
    Character* character = ctx.getCharacterByLightCone(*this);
    std::vector<Character*>& party = ctx.getParty();
    
    BuffEntry buff = {};
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_DAY_ONE_OF_MY_NEW_LIFE_ELEMENT_RES_UP;
    buff.type = BUFF_ALL_ELEMENT_RES_UP;
    buff.isChar = true;
    buff.value = getElementRes();
    buff.duration = -1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_FOREVER;

    bool alreadyHasBuff = std::any_of(party.begin(), party.end(), [&](Character* ally) {
        return ally->isBuffActive(BUFFID_DAY_ONE_OF_MY_NEW_LIFE_ELEMENT_RES_UP);
    });

    if(!alreadyHasBuff) 
    {
        for(Character* ally : party)    ally->addBuff(buff);
    }
}
