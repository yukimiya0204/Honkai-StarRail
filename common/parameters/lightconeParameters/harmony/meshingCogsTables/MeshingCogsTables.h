#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class MeshingCogsTables : public lightconeTable {
public:
    MeshingCogsTables();
    ~MeshingCogsTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return MeshingCogs_EPTable.Get(); }

private:
    LightconeTable MeshingCogs_EPTable;
};
