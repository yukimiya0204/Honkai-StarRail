#pragma once

#include "../../../LightconeTable.h"

class RiverFlowsInSpringTables : public lightconeTable {
public:
    RiverFlowsInSpringTables();
    ~RiverFlowsInSpringTables();

    void Inititalize(int* level) override;
    float getSpdBoostTables() const { return RiverFlowsInSpring_SpdBoostTable.Get(); }
    float getDmgBoostTables() const { return RiverFlowsInSpring_DmgBoostTable.Get(); }

private:
    TrajectoryTable RiverFlowsInSpring_SpdBoostTable;
    TrajectoryTable RiverFlowsInSpring_DmgBoostTable;
};
