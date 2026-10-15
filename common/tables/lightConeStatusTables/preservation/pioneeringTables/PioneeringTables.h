#pragma once

#include "../../../LightConeTable.h"

class PioneeringTables : public LightConeTable {
public:
    PioneeringTables();
    ~PioneeringTables();

    void Inititalize(int* level) override;
    float getHpHealRateTables() const { return Pioneering_HpHealRateTable.Get(); }

private:
    TrajectoryTable Pioneering_HpHealRateTable;
};
