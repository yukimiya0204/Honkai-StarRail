#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/remembrance/geniusesGreetingsTables/GeniusesGreetingsTables.h"
class GeniusesGreetings : public lightcone {
public:
    GeniusesGreetings(int rank);
private:
    GeniusesGreetingsTables mTable;
};