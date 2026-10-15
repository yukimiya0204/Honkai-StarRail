#pragma once

#include "../../../LightConeTable.h"

class PastAndFutureTables : public LightConeTable {
public:
    PastAndFutureTables();
    ~PastAndFutureTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return PastAndFuture_DmgBoostTable.Get(); }

private:
    TrajectoryTable PastAndFuture_DmgBoostTable;
};
