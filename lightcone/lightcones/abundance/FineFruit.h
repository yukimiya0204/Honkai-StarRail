#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/abundance/fineFruitTables/FineFruitTables.h"
class FineFruit : public Lightcone {
public:
    FineFruit(int rank);
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    FineFruitTables mTable;
};
