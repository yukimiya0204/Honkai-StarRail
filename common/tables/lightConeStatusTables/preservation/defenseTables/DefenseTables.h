#pragma once

#include "../../../LightConeTable.h"

class DefenseTables : public LightConeTable {
public:
    DefenseTables();
    ~DefenseTables();

    void Inititalize(int* level) override;
    float getHpHealRateTables() const { return Defense_HpHealRateTable.Get(); }

private:
    TrajectoryTable Defense_HpHealRateTable;
};
