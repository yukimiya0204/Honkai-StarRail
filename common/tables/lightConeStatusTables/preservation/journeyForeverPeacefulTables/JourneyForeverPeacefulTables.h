#pragma once

#include "../../../LightConeTable.h"

class JourneyForeverPeacefulTables : public LightConeTable {
public:
    JourneyForeverPeacefulTables();
    ~JourneyForeverPeacefulTables();

    void Inititalize(int* level) override;
    float getShieldBoostTables() const { return JourneyForeverPeaceful_ShieldBoostTable.Get(); }
    float getDmgBoostTables() const { return JourneyForeverPeaceful_DmgBoostTable.Get(); }

private:
    TrajectoryTable JourneyForeverPeaceful_ShieldBoostTable;
    TrajectoryTable JourneyForeverPeaceful_DmgBoostTable;
};
