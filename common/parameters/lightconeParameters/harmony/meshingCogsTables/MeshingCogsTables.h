#pragma once

#include "../../../LightconeTable.h"

class MeshingCogsTables : public lightconeTable {
public:
    MeshingCogsTables();
    ~MeshingCogsTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return MeshingCogs_EPTable.Get(); }

private:
    TrajectoryTable MeshingCogs_EPTable;
};
