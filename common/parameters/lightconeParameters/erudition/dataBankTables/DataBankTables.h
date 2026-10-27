#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class DataBankTables : public lightconeTable {
public:
    DataBankTables();
    ~DataBankTables();

    void Inititalize(int* level) override;
    float getUltDmgBoostTables() const { return DataBank_UltDmgBoostTable.Get(); }

private:
    LightconeTable DataBank_UltDmgBoostTable;
};
