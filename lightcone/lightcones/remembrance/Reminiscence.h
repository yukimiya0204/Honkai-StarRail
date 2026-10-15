#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/remembrance/reminiscenceTables/ReminiscenceTables.h"
class Reminiscence : public LightCone {
public:
    Reminiscence(int rank);
private:
    ReminiscenceTables mTable;
};
