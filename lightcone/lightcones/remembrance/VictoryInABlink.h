#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/remembrance/victoryInABlinkTables/VictoryInABlinkTables.h"
//@class : VictoryInABlink :
//
//@class : detail
// @@
//
//@class public

class VictoryInABlink : public Lightcone {
public:
    VictoryInABlink(int rank);
private:
  VictoryInABlinkTables mTable;
};