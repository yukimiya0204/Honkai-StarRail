#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : RiverFlowsInSpringTables :
//
//@class : detail
// @@
//
//@class public
// @func : getSpdBoostTables
// @func : Get
// @func : getDmgBoostTables

class RiverFlowsInSpringTables : public lightconeTable {
public:
    RiverFlowsInSpringTables();
    ~RiverFlowsInSpringTables();

    void Inititalize(int* level) override;
    float getSpdBoostTables() const { return riverFlowsInSpring_SpdBoostTable.Get(); }
    float getDmgBoostTables() const { return riverFlowsInSpring_DmgBoostTable.Get(); }

private:
    LightconeTable riverFlowsInSpring_SpdBoostTable;
    LightconeTable riverFlowsInSpring_DmgBoostTable;
};
