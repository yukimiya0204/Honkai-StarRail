#pragma once

#include "../../../LightConeTable.h"

class DanceDanceDanceTables : public LightConeTable {
public:
    DanceDanceDanceTables();
    ~DanceDanceDanceTables();

    void Inititalize(int* level) override;
    float getAdvanceRateTables() const { return DanceDanceDance_AdvanceRateTable.Get(); }

private:
    TrajectoryTable DanceDanceDance_AdvanceRateTable;
};
