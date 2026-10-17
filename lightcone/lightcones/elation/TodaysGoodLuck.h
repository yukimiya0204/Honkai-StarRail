#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/elation/todaysGoodLuckTables/TodaysGoodLuckTables.h"
class TodaysGoodLuck : public lightcone {
public:
    TodaysGoodLuck(int rank);
private:
    TodaysGoodLuckTables mTable;
};