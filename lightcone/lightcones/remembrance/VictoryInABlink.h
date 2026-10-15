#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/remembrance/victoryInABlinkTables/VictoryInABlinkTables.h"
class VictoryInABlink : public LightCone {
public:
    VictoryInABlink(int rank);
private:
    VictoryInABlinkTables mTable;
};