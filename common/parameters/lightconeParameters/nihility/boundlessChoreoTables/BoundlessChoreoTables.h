#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : BoundlessChoreoTables :
//
//@class : detail
// @@
//
//@class public
// @func : getCritRateBoostTables
// @func : Get
// @func : getCritDmgBoostTables

class BoundlessChoreoTables : public lightconeTable {
public:
    BoundlessChoreoTables();
    ~BoundlessChoreoTables();

    void Inititalize(int* level) override;
    float getCritRateBoostTables() const { return boundlessChoreo_CritRateBoostTable.Get(); }
    float getCritDmgBoostTables() const { return boundlessChoreo_CritDmgBoostTable.Get(); }

private:
    LightconeTable boundlessChoreo_CritRateBoostTable;
    LightconeTable boundlessChoreo_CritDmgBoostTable;
};
