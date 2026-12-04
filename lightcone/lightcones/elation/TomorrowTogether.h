#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/elation/tomorrowTogetherTables/TomorrowTogetherTables.h"
//@class : TomorrowTogether :
//
//@class : detail
// @@
//
//@class public

class TomorrowTogether : public Lightcone {
public:
    TomorrowTogether(int rank);
private:
  TomorrowTogetherTables mTable;
};