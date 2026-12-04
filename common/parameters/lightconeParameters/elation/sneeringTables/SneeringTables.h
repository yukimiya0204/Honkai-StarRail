#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : SneeringTables :
//
//@class : detail
// @@
//
//@class public
// @func : getCritDmgTables
// @func : Get

class SneeringTables : public lightconeTable {
public:
    SneeringTables();
    ~SneeringTables();

    void Inititalize(int* level) override;
    float getCritDmgTables() const { return sneering_CritDmgTable.Get(); }

private:
    LightconeTable sneering_CritDmgTable;
};
