#include "MeshingCogs.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

MeshingCogs::MeshingCogs(int rank)
{
    id = lightcone_ID_Meshing_Cogs;
    name = "Meshing Cogs";
    classkey = "MeshingCogs";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_HARMONY;
    restoredThisTurn = false;
}



void MeshingCogs::onWarmerAttackEnd(std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    if(restoredThisTurn) return;
    character->gainEP(mTable.getEPTables());
    restoredThisTurn = true;
}

void MeshingCogs::onWarmerHit(Enemy*, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    if(restoredThisTurn) return;
    character->gainEP(mTable.getEPTables());
    restoredThisTurn = true;
}

void MeshingCogs::onMyTurnStart(CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    restoredThisTurn = false;
}