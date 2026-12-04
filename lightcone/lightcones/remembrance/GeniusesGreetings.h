#pragma once

#include "..\..\Lightcone.h"


#include "../../../common/parameters/lightconeParameters/remembrance/geniusesGreetingsTables/GeniusesGreetingsTables.h"
//@class : GeniusesGreetings :
//
//@class : detail
// @@
//
//@class public

class GeniusesGreetings : public Lightcone {
public:
    GeniusesGreetings(int rank);
private:
    GeniusesGreetingsTables mTable;
};