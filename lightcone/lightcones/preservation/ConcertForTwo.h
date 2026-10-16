#pragma once

#include "..\..\LightCone.h"
#include "../../../common/tables/lightConeStatusTables/preservation/concertForTwoTables/ConcertForTwoTables.h"

class ConcertForTwo : public LightCone {
public:
    ConcertForTwo(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    ConcertForTwoTables mTable;
};