#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/preservation/landausChoiceTables/LandausChoiceTables.h"
class LandausChoice : public LightCone {
public:
    LandausChoice(int rank);
    void onEquip(BattleContext& ctx) override;
private:

    LandausChoiceTables mTable;
};