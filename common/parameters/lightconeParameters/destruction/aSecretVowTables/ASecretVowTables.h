#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : ASecretVowTables :
//
//@class : detail
// @@
//
//@class public
// @func : getDmgBoostTables
// @func : Get

class ASecretVowTables : public lightconeTable {
public:
    ASecretVowTables();
    ~ASecretVowTables();

    void Inititalize(int* level) override;
    float getDmgBoostTables() const { return ASecretVow_DmgBoostTable.Get(); }

private:
    LightconeTable ASecretVow_DmgBoostTable;
};
