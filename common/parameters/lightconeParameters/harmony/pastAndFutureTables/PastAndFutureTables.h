#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class PastAndFutureTables : public lightconeTable {
public:
    PastAndFutureTables();
    ~PastAndFutureTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return PastAndFuture_DmgBoostTable.Get(); }

private:
    LightconeTable PastAndFuture_DmgBoostTable;
};
