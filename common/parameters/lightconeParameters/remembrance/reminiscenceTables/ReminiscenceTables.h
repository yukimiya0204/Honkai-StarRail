#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ReminiscenceTables :
//
//@class : detail
// @@
//
//@class public

class ReminiscenceTables : public lightconeTable {
public:
    ReminiscenceTables();
    ~ReminiscenceTables();

    void Inititalize(int* level) override;

private:
};
