#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class DefenseTables : public lightconeTable {
public:
    DefenseTables();
    ~DefenseTables();

    void Inititalize(int* level) override;
    float getHpHealRateTables() const { return Defense_HpHealRateTable.Get(); }

private:
    LightconeTable Defense_HpHealRateTable;
};
