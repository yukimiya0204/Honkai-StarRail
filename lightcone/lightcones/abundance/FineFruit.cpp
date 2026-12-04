#include "FineFruit.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

FineFruit::FineFruit(int rank)
{
    id = lightcone_ID_Fine_Fruit;
    name = "Fine Fruit";
    classkey = "FineFruit";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ABUNDANCE;
}



void FineFruit::onBattleStart(CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    for(Character* member : g_ctx->getParty())
    {
        member->gainEP(mTable.getEPTables());
    }
}
