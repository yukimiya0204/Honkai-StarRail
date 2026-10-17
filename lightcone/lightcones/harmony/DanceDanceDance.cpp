#include "DanceDanceDance.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\battle\ActionPoints.h"

DanceDanceDance::DanceDanceDance(int rank)
{
    id = LIGHTCONE_ID_Dance_Dance_Dance;
    name = "Dance! Dance! Dance!";
    classkey = "DanceDanceDance";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_HARMONY;
}



void DanceDanceDance::onWarmerUltimate(BattleContext& ctx, std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = ctx.getCharacterByLightCone(*this);
    ActionPoints& actionPoints = ctx.getActionPoints();
    for (Character* member : ctx.getParty()) {
        if (member == character) continue;
        actionPoints.ActionPoints_plus_percent(actionPoints.getSearchUnit(member), mTable.getAdvanceRateTables());
    }
}