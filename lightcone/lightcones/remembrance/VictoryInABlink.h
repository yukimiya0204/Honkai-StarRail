#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/remembrance/victoryInABlinkTables/VictoryInABlinkTables.h"
class VictoryInABlink : public lightcone {
public:
    VictoryInABlink(int rank);
private:
    VictoryInABlinkTables mTable;
};