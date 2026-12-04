#include "Sneering.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

Sneering::Sneering(int rank)
{
    id = 251;
    name = "Sneering";
    classkey = "Sneering";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
}

void Sneering::onEquip(CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    character->status.CritDmg += mTable.getCritDmgTables();
}
