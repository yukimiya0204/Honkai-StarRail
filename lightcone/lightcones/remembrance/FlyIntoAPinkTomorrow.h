#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/remembrance/flyIntoAPinkTomorrowTables/FlyIntoAPinkTomorrowTables.h"
class FlyIntoAPinkTomorrow : public LightCone {
public:
    FlyIntoAPinkTomorrow(int rank);
private:
    FlyIntoAPinkTomorrowTables mTable;
};