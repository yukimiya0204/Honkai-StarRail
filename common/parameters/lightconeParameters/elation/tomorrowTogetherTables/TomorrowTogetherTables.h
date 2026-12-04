#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : TomorrowTogetherTables :
//
//@class : detail
// @@
//
//@class public

class TomorrowTogetherTables : public lightconeTable {
public:
    TomorrowTogetherTables();
    ~TomorrowTogetherTables();

    void Inititalize(int* level) override;

private:
};
