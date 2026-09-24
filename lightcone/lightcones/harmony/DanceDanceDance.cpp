#include "DanceDanceDance.h"
#include "../../../battle/BattleContext.h"
#include "../../../battle/ActionPoints.h"

DanceDanceDance::DanceDanceDance(int rank)
{
    id = LIGHTCONE_ID_Dance_Dance_Dance;
    name = "Dance! Dance! Dance!";
    classkey = "DanceDanceDance";
    this->rank = rank;
    path = PATH_HARMONY;
}

float DanceDanceDance::getAdvanceRate() const
{
    const float table[] = {0.16f, 0.18f, 0.20f, 0.22f, 0.24f};
    return table[rank - 1];
}

void DanceDanceDance::onUltimate(Character* character, BattleContext& ctx, std::vector<Enemy*>&)
{
    ActionPoints& actionPoints = ctx.getActionPoints();
    for (Character* member : ctx.getParty()) {
        if (member == character) continue;
        actionPoints.ActionPoints_plus_percent(actionPoints.getSearchUnit(member), getAdvanceRate());
    }
}