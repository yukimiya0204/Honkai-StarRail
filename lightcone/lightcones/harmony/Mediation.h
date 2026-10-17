#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/harmony/mediationTables/MediationTables.h"
class Mediation : public lightcone {
public:
    Mediation(int rank);
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    MediationTables mTable;
};
