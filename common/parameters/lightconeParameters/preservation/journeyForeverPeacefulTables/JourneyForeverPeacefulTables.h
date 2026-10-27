#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class JourneyForeverPeacefulTables : public lightconeTable {
public:
    JourneyForeverPeacefulTables();
    ~JourneyForeverPeacefulTables();

    void Inititalize(int* level) override;
    float getShieldBoostTables() const { return JourneyForeverPeaceful_ShieldBoostTable.Get(); }
    float getDmgBoostTables() const { return JourneyForeverPeaceful_DmgBoostTable.Get(); }

private:
    LightconeTable JourneyForeverPeaceful_ShieldBoostTable;
    LightconeTable JourneyForeverPeaceful_DmgBoostTable;
};
