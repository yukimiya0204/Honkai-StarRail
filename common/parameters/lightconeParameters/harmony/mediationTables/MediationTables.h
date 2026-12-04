#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : MediationTables :
//
//@class : detail
// @@
//
//@class public
// @func : getSpdBoostTables
// @func : Get

class MediationTables : public lightconeTable {
public:
    MediationTables();
    ~MediationTables();

    void Inititalize(int* level) override;
    float getSpdBoostTables() const { return mediation_SpdBoostTable.Get(); }

private:
    LightconeTable mediation_SpdBoostTable;
};
