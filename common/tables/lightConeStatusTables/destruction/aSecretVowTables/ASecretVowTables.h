#pragma once

#include "../../../LightConeTable.h"

class ASecretVowTables : public LightConeTable {
public:
    ASecretVowTables();
    ~ASecretVowTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return ASecretVow_DmgBoostTable.Get(); }

private:
    TrajectoryTable ASecretVow_DmgBoostTable;
};
