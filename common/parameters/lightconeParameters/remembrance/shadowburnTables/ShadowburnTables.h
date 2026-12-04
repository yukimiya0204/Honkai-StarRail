#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ShadowburnTables :
//
//@class : detail
// @@
//
//@class public

class ShadowburnTables : public lightconeTable {
public:
    ShadowburnTables();
    ~ShadowburnTables();

    void Inititalize(int* level) override;

private:
};
