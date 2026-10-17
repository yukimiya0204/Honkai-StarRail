#pragma once

#include "../../../LightconeTable.h"

class PioneeringTables : public lightconeTable {
public:
    PioneeringTables();
    ~PioneeringTables();

    void Inititalize(int* level) override;
    float getHpHealRateTables() const { return Pioneering_HpHealRateTable.Get(); }

private:
    TrajectoryTable Pioneering_HpHealRateTable;
};
