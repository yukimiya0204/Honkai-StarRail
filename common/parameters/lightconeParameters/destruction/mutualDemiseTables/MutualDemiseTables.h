#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class MutualDemiseTables : public lightconeTable {
public:
    MutualDemiseTables();
    ~MutualDemiseTables();

    void Inititalize(int* level) override;
    float getCritRateTables() const { return MutualDemise_CritRateTable.Get(); }
    float getStandardHpValue() const { return standardHp; }

    float& getStandardHp() { return standardHp; }

private:
    LightconeTable MutualDemise_CritRateTable;
    float standardHp = 0.80f;
};
