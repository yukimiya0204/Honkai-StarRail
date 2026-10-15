#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/destruction/aTrailOfBygoneBloodTables/ATrailOfBygoneBloodTables.h"
class ATrailOfBygoneBlood : public LightCone {
public:
    ATrailOfBygoneBlood(int rank);
    void onEquip(BattleContext& ctx) override;
private:

    ATrailOfBygoneBloodTables mTable;
};