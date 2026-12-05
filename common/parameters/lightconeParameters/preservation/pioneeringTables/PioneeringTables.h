#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : PioneeringTables :
//
//@class : detail
// @@


class PioneeringTables : public lightconeTable {
public:
    PioneeringTables();
    ~PioneeringTables();

    void Inititalize(int* level) override;
    float getHpHealRateTables() const { return pioneering_HpHealRateTable.Get(); }

private:
    LightconeTable pioneering_HpHealRateTable;
};
