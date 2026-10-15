#pragma once

#include "../../../LightConeTable.h"

class MeshingCogsTables : public LightConeTable {
public:
    MeshingCogsTables();
    ~MeshingCogsTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return MeshingCogs_EPTable.Get(); }

private:
    TrajectoryTable MeshingCogs_EPTable;
};
