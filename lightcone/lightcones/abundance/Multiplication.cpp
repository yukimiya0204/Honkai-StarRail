#include "Multiplication.h"
#include "..\..\..\battle\ActionPoints.h"
#include "..\..\..\battle\BattleContext.h"
    
Multiplication::Multiplication(int rank)
{
    id = lightcone_ID_Multiplication;
    name = "Multiplication";
    classkey = "Multiplication";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_ABUNDANCE;
}



void Multiplication::onWarmerBasicAttackEnd(std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    ActionPoints& ap = g_ctx->getActionPoints();
    ap.ActionPoints_plus_percent(ap.getSearchUnit(character), mTable.getActionPointsTables());
}
