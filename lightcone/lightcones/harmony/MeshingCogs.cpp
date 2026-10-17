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



void MeshingCogs::onWarmerAttackEnd(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(restoredThisTurn) return;
    character->gainEP(mTable.getEPTables());
    restoredThisTurn = true;
}

void MeshingCogs::onWarmerHit(BattleContext& ctx, Enemy*, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    if(restoredThisTurn) return;
    character->gainEP(mTable.getEPTables());
    restoredThisTurn = true;
}

void MeshingCogs::onMyTurnStart(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    restoredThisTurn = false;
}