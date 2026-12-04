#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : PastAndFutureTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDmgBoostTables
// @func : Get

class PastAndFutureTables : public lightconeTable {
public:
    PastAndFutureTables();
    ~PastAndFutureTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return pastAndFuture_DmgBoostTable.Get(); }

private:
    LightconeTable pastAndFuture_DmgBoostTable;
};
