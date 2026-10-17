#pragma once

#include "..\..\Lightcone.h"
#include "../../../common/parameters/lightconeParameters/preservation/concertForTwoTables/ConcertForTwoTables.h"

class ConcertForTwo : public Lightcone {
public:
    ConcertForTwo(int rank);
    void onEquip(BattleContext& ctx, CharacterID characterId) override;
    void onTurnStart(BattleContext& ctx, CharacterID characterId) override;
private:
    ConcertForTwoTables mTable;
};