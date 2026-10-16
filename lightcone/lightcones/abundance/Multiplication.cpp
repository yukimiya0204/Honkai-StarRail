#include "Multiplication.h"
#include "..\..\..\battle\ActionPoints.h"
#include "..\..\..\battle\BattleContext.h"
    
Multiplication::Multiplication(int rank)
{
    id = LIGHTCONE_ID_Multiplication;
    name = "Multiplication";
    classkey = "Multiplication";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ABUNDANCE;
}



void Multiplication::onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    ActionPoints& ap = ctx.getActionPoints();
    ap.ActionPoints_plus_percent(ap.getSearchUnit(character), mTable.getActionPointsTables());
}
