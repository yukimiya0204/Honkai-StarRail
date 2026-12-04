#include "DanceDanceDance.h"
#include "..\..\..\battle\BattleContext.h"
#include "..\..\..\battle\ActionPoints.h"

DanceDanceDance::DanceDanceDance(int rank)
{
    id = lightcone_ID_Dance_Dance_Dance;
    name = "Dance! Dance! Dance!";
    classkey = "DanceDanceDance";
    this->rank = rank;
    mTable.Inititalize(&this->rank);
    path = PATH_HARMONY;
}



void DanceDanceDance::onWarmerUltimate(std::vector<Enemy*>&, int select, CharacterID characterId)
{
    Character* character = g_ctx->getCharacterBylightcone(*this);
    ActionPoints& actionPoints = g_ctx->getActionPoints();
    for (Character* member : g_ctx->getParty()) {
        if (member == character) continue;
        actionPoints.ActionPoints_plus_percent(actionPoints.getSearchUnit(member), mTable.getAdvanceRateTables());
    }
}