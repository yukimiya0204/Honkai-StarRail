#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/nihility/voidTables/VoidTables.h"
class Void : public LightCone {
public:
    Void(int rank);
    void onBattleStart(BattleContext& ctx, CharacterID characterId) override;

private:

    VoidTables mTable;
};
