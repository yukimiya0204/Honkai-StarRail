#pragma once

#include "../../../LightConeTable.h"

class BoundlessChoreoTables : public LightConeTable {
public:
    BoundlessChoreoTables();
    ~BoundlessChoreoTables();

    void Inititalize(int* level) override;
    float getCritRateBoostTables() const { return BoundlessChoreo_CritRateBoostTable.Get(); }
    float getCritDmgBoostTables() const { return BoundlessChoreo_CritDmgBoostTable.Get(); }

private:
    TrajectoryTable BoundlessChoreo_CritRateBoostTable;
    TrajectoryTable BoundlessChoreo_CritDmgBoostTable;
};
