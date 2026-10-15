#pragma once

#include "..\..\LightCone.h"
#include "../../../common/tables/lightConeStatusTables/preservation/concertForTwoTables/ConcertForTwoTables.h"

class ConcertForTwo : public LightCone {
public:
    ConcertForTwo(int rank);
    void onEquip(BattleContext& ctx) override;
    void onTurnStart(BattleContext& ctx) override;
private:
    ConcertForTwoTables mTable;
};