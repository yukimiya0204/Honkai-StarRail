#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : FlyIntoAPinkTomorrowTables :
//
//@class : detail
// @@
//
//@class public

class FlyIntoAPinkTomorrowTables : public lightconeTable {
public:
    FlyIntoAPinkTomorrowTables();
    ~FlyIntoAPinkTomorrowTables();

    void Inititalize(int* level) override;

private:
};
