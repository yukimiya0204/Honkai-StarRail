#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : JourneyForeverPeacefulTables :
//
//@class : detail
// @@
//
//@class public
// @func : getShieldBoostTables
// @func : Get
// @func : getDmgBoostTables

class JourneyForeverPeacefulTables : public lightconeTable {
public:
    JourneyForeverPeacefulTables();
    ~JourneyForeverPeacefulTables();

    void Inititalize(int* level) override;
    float getShieldBoostTables() const { return journeyForeverPeaceful_ShieldBoostTable.Get(); }
    float getDmgBoostTables() const { return journeyForeverPeaceful_DmgBoostTable.Get(); }

private:
    LightconeTable journeyForeverPeaceful_ShieldBoostTable;
    LightconeTable journeyForeverPeaceful_DmgBoostTable;
};
