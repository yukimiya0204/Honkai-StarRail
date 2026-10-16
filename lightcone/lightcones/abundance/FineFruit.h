#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/abundance/fineFruitTables/FineFruitTables.h"
class FineFruit : public LightCone {
public:
    FineFruit(int rank);
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    FineFruitTables mTable;
};
