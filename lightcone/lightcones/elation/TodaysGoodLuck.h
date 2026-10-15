#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/elation/todaysGoodLuckTables/TodaysGoodLuckTables.h"
class TodaysGoodLuck : public LightCone {
public:
    TodaysGoodLuck(int rank);
private:
    TodaysGoodLuckTables mTable;
};