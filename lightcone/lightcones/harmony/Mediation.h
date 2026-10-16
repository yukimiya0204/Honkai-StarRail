#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/harmony/mediationTables/MediationTables.h"
class Mediation : public LightCone {
public:
    Mediation(int rank);
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    MediationTables mTable;
};
