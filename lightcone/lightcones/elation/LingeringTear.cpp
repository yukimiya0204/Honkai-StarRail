#include "LingeringTear.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"

LingeringTear::LingeringTear(int rank)
{
    id = 250;
    name = "Lingering Tear";
    classkey = "LingeringTear";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
}

void LingeringTear::onEquip(CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    character->status.CritDmg += mTable.getCritDmgTables();
}
