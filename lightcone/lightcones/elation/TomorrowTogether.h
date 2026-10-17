#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/elation/tomorrowTogetherTables/TomorrowTogetherTables.h"
class TomorrowTogether : public lightcone {
public:
    TomorrowTogether(int rank);
private:
    TomorrowTogetherTables mTable;
};