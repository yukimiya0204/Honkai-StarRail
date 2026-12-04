#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : MakeTheWorldClamorTables :
//
//@class : detail
// @@
//
//@class public
// @func : getEPTables
// @func : Get
// @func : getUltDmgBoostTables

class MakeTheWorldClamorTables : public lightconeTable {
public:
    MakeTheWorldClamorTables();
    ~MakeTheWorldClamorTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return makeTheWorldClamor_EPTable.Get(); }
    float getUltDmgBoostTables() const { return makeTheWorldClamor_UltDmgBoostTable.Get(); }

private:
    LightconeTable makeTheWorldClamor_EPTable;
    LightconeTable makeTheWorldClamor_UltDmgBoostTable;
};
