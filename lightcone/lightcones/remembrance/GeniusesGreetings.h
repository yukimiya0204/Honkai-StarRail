#pragma once

#include "..\..\LightCone.h"


#include "../../../common/tables/lightConeStatusTables/remembrance/geniusesGreetingsTables/GeniusesGreetingsTables.h"
class GeniusesGreetings : public LightCone {
public:
    GeniusesGreetings(int rank);
private:
    GeniusesGreetingsTables mTable;
};