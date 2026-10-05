#include "MeshingCogs.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

MeshingCogs::MeshingCogs(int rank)
{
    id = LIGHTCONE_ID_Meshing_Cogs;
    name = "Meshing Cogs";
    classkey = "MeshingCogs";
    this->rank = rank;
    path = PATH_HARMONY;
    restoredThisTurn = false;
}

float MeshingCogs::getEP() const
{
    const float table[] = {4.0f, 5.0f, 6.0f, 7.0f, 8.0f};
    return table[rank - 1];
}

void MeshingCogs::onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>&)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(restoredThisTurn) return;
    character->gainEP(getEP());
    restoredThisTurn = true;
}

void MeshingCogs::onWarmerHit(BattleContext& ctx, Enemy*)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    if(restoredThisTurn) return;
    character->gainEP(getEP());
    restoredThisTurn = true;
}

void MeshingCogs::onMyTurnStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    restoredThisTurn = false;
}