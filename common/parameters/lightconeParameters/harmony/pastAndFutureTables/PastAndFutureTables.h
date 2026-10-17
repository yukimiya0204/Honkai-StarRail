#pragma once

#include "../../../LightconeTable.h"

class PastAndFutureTables : public lightconeTable {
public:
    PastAndFutureTables();
    ~PastAndFutureTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return PastAndFuture_DmgBoostTable.Get(); }

private:
    TrajectoryTable PastAndFuture_DmgBoostTable;
};
