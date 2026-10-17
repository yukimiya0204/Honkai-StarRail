#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/harmony/inPursuitOfTheWindTables/InPursuitOfTheWindTables.h"
class InPursuitOfTheWind : public LightCone {
public:
    InPursuitOfTheWind(int rank);
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    InPursuitOfTheWindTables mTable;
};