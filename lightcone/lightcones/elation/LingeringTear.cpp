#include "LingeringTear.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\character\Character.h"
#include "..\..\..\battle\BattleContext.h"

LingeringTear::LingeringTear(int rank)
{
    id = 250;
    name = "Lingering Tear";
    classkey = "LingeringTear";
    this->rank = rank;
}

void LingeringTear::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    const float table[] = {0.20f, 0.25f, 0.30f, 0.35f, 0.40f};
    character->status.CritDmg += table[rank - 1];
}
