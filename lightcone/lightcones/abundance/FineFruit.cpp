#include "FineFruit.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

FineFruit::FineFruit(int rank)
{
    id = LIGHTCONE_ID_Fine_Fruit;
    name = "Fine Fruit";
    classkey = "FineFruit";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ABUNDANCE;
}



void FineFruit::onBattleStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    for(Character* member : ctx.getParty())
    {
        member->gainEP(mTable.getEPTables());
    }
}
