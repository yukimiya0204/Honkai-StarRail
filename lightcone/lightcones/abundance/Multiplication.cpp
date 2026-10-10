#include "Multiplication.h"
#include "..\..\..\battle\ActionPoints.h"
#include "..\..\..\battle\BattleContext.h"
    
Multiplication::Multiplication(int rank)
{
    id = LIGHTCONE_ID_Multiplication;
    name = "Multiplication";
    classkey = "Multiplication";
    this->rank = rank;
    path = PATH_ABUNDANCE;
}

float Multiplication::getActionPoints() const
{
    const float table[] = {0.12f, 0.14f, 0.16f, 0.18f, 0.20f};
    return table[rank - 1];
}

void Multiplication::onWarmerBasicAttackEnd(BattleContext& ctx, std::vector<Enemy*>&, int select)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    ActionPoints& ap = ctx.getActionPoints();
    ap.ActionPoints_plus_percent(ap.getSearchUnit(character), getActionPoints());
}
