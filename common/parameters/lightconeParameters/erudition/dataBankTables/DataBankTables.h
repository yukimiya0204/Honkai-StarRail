#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"
//@class : DataBankTables :
//
//@class : detail
// @@
//
//@class public
// @func : getUltDmgBoostTables
// @func : Get

class DataBankTables : public lightconeTable {
public:
    DataBankTables();
    ~DataBankTables();

    void Inititalize(int* level) override;
    float getUltDmgBoostTables() const { return dataBank_UltDmgBoostTable.Get(); }

private:
    LightconeTable dataBank_UltDmgBoostTable;
};
