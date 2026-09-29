#include "Sneering.h"
#include "../../../battle/BattleContext.h"
#include "../../../character/Character.h"
#include "../../../battle/BattleContext.h"

Sneering::Sneering(int rank)
{
    id = 251;
    name = "Sneering";
    classkey = "Sneering";
    this->rank = rank;
}

void Sneering::onEquip(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    const float table[] = {0.16f, 0.20f, 0.24f, 0.28f, 0.32f};
    character->status.CritDmg += table[rank - 1];
}
