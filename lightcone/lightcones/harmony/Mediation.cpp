#include "Mediation.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

Mediation::Mediation(int rank)
{
    id = lightcone_ID_Mediation;
    name = "Mediation";
    classkey = "Mediation";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_HARMONY;
}



void Mediation::onBattleStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    std::vector<Character*> party = ctx.getParty();
    BuffEntry buff;
    buff.sourceId = character->id;
    buff.uniqueId = -1;
    buff.either = BUFF;
    buff.buffId = BUFFID_MEDIATION_SPD_UP;
    buff.type = BUFF_SPD_VALUE_UP;
    buff.isOwnBuff = false;
    buff.isChar = true;
    buff.isSkill = false;
    buff.isDoT = false;
    buff.value = mTable.getSpdBoostTables();
    buff.duration = 1;
    buff.stack = -1;
    buff.ableCount = -1;
    buff.durationType = DURATION_TYPE_TURN;

    for (auto& c : party) 
    {
        c->addBuff(buff);
    }

}
