#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/harmony/chorusTables/ChorusTables.h"
class Chorus : public LightCone {
public:
    Chorus(int rank);

    void onBattleStart(BattleContext& ctx) override;

private:

    ChorusTables mTable;
};
