#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class DanceDanceDanceTables : public lightconeTable {
public:
    DanceDanceDanceTables();
    ~DanceDanceDanceTables();

    void Inititalize(int* level) override;
    float getAdvanceRateTables() const { return DanceDanceDance_AdvanceRateTable.Get(); }

private:
    LightconeTable DanceDanceDance_AdvanceRateTable;
};
