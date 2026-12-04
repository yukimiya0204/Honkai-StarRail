#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : FineFruitTables :
//
//@class : detail
// @@
//
//@class public
// @func : getEPTables
// @func : Get

class FineFruitTables : public lightconeTable {
public:
    FineFruitTables();
    ~FineFruitTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return fineFruit_EPTable.Get(); }

private:
    LightconeTable fineFruit_EPTable;
};
