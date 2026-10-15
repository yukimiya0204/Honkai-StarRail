#pragma once

#include "../../../LightConeTable.h"

class MutualDemiseTables : public LightConeTable {
public:
    MutualDemiseTables();
    ~MutualDemiseTables();

    void Inititalize(int* level) override;
    float getCritRateTables() const { return MutualDemise_CritRateTable.Get(); }
    float getStandardHpValue() const { return standardHp; }

    float& getStandardHp() { return standardHp; }

private:
    TrajectoryTable MutualDemise_CritRateTable;
    float standardHp = 0.80f;
};
