#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class MediationTables : public lightconeTable {
public:
    MediationTables();
    ~MediationTables();

    void Inititalize(int* level) override;
    float getSpdBoostTables() const { return Mediation_SpdBoostTable.Get(); }

private:
    LightconeTable Mediation_SpdBoostTable;
};
