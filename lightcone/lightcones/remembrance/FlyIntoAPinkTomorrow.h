#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/remembrance/flyIntoAPinkTomorrowTables/FlyIntoAPinkTomorrowTables.h"
//@class : FlyIntoAPinkTomorrow :
//
//@class : detail
// @@
//
//@class public

class FlyIntoAPinkTomorrow : public Lightcone {
public:
    FlyIntoAPinkTomorrow(int rank);
private:
    FlyIntoAPinkTomorrowTables mTable;
};