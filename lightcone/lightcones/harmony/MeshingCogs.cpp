#include "MeshingCogs.h"
#include "../../../character/Character.h"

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

void MeshingCogs::onAttack(Character* character, BattleContext& ctx, std::vector<Enemy*>&)
{
    if(restoredThisTurn) return;
    character->gainEP(getEP());
    restoredThisTurn = true;
}

void MeshingCogs::onHit(Character* character, BattleContext& ctx, Enemy*)
{
    if(restoredThisTurn) return;
    character->gainEP(getEP());
    restoredThisTurn = true;
}

void MeshingCogs::onMyTurnStart(Character* character, BattleContext& ctx, std::vector<Enemy*>&)
{
    restoredThisTurn = false;
}