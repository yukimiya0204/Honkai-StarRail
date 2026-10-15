#pragma once

#include "../../../LightConeTable.h"

class MediationTables : public LightConeTable {
public:
    MediationTables();
    ~MediationTables();

    void Inititalize(int* level) override;
    float getSpdBoostTables() const { return Mediation_SpdBoostTable.Get(); }

private:
    TrajectoryTable Mediation_SpdBoostTable;
};
