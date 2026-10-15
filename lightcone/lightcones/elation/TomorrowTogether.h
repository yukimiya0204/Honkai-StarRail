#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/elation/tomorrowTogetherTables/TomorrowTogetherTables.h"
class TomorrowTogether : public LightCone {
public:
    TomorrowTogether(int rank);
private:
    TomorrowTogetherTables mTable;
};