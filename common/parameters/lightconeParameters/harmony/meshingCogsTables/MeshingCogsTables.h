#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : MeshingCogsTables :
//
//@class : detail
// @@
//
//@class public
// @func : getEPTables
// @func : Get

class MeshingCogsTables : public lightconeTable {
public:
    MeshingCogsTables();
    ~MeshingCogsTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return meshingCogs_EPTable.Get(); }

private:
    LightconeTable meshingCogs_EPTable;
};
