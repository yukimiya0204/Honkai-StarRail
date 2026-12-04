#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : GeniusesGreetingsTables :
//
//@class : detail
// @@
//
//@class public

class GeniusesGreetingsTables : public lightconeTable {
public:
    GeniusesGreetingsTables();
    ~GeniusesGreetingsTables();

    void Inititalize(int* level) override;

private:
};
