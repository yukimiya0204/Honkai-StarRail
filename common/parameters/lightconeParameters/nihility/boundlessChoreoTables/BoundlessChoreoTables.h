#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class BoundlessChoreoTables : public lightconeTable {
public:
    BoundlessChoreoTables();
    ~BoundlessChoreoTables();

    void Inititalize(int* level) override;
    float getCritRateBoostTables() const { return BoundlessChoreo_CritRateBoostTable.Get(); }
    float getCritDmgBoostTables() const { return BoundlessChoreo_CritDmgBoostTable.Get(); }

private:
    LightconeTable BoundlessChoreo_CritRateBoostTable;
    LightconeTable BoundlessChoreo_CritDmgBoostTable;
};
