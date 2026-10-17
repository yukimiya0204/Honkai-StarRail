#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/harmony/inPursuitOfTheWindTables/InPursuitOfTheWindTables.h"
class InPursuitOfTheWind : public Lightcone {
public:
    InPursuitOfTheWind(int rank);
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    InPursuitOfTheWindTables mTable;
};