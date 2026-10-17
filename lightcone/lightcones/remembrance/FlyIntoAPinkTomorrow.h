#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/remembrance/flyIntoAPinkTomorrowTables/FlyIntoAPinkTomorrowTables.h"
class FlyIntoAPinkTomorrow : public Lightcone {
public:
    FlyIntoAPinkTomorrow(int rank);
private:
    FlyIntoAPinkTomorrowTables mTable;
};