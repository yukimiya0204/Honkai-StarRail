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

void Sneering::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterBylightcone(*this);
    character->status.CritDmg += mTable.getCritDmgTables();
}
