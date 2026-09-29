#include "FineFruit.h"
#include "../../../character/Character.h"
#include "../../../battle/BattleContext.h"

FineFruit::FineFruit(int rank)
{
    id = LIGHTCONE_ID_Fine_Fruit;
    name = "Fine Fruit";
    classkey = "FineFruit";
    this->rank = rank;
    path = PATH_ABUNDANCE;
}

float FineFruit::getEP() const
{
    const float table[] = {6.0f, 7.5f, 9.0f, 10.5f, 12.0f};
    return table[rank - 1];
}

void FineFruit::onBattleStart(BattleContext& ctx)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    for(Character* member : ctx.getParty())
    {
        member->gainEP(getEP());
    }
}
