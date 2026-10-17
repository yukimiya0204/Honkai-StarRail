#pragma once

#include "../../../LightconeTable.h"

class ASecretVowTables : public lightconeTable {
public:
    ASecretVowTables();
    ~ASecretVowTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return ASecretVow_DmgBoostTable.Get(); }

private:
    TrajectoryTable ASecretVow_DmgBoostTable;
};
