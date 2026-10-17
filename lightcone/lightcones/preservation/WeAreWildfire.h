#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/preservation/weAreWildfireTables/WeAreWildfireTables.h"
class WeAreWildfire : public LightCone {
public:
    WeAreWildfire(int rank);
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;
private:

    WeAreWildfireTables mTable;
};