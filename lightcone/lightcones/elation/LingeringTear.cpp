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

void LingeringTear::onEquip(BattleContext& ctx, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    character->status.CritDmg += mTable.getCritDmgTables();
}
