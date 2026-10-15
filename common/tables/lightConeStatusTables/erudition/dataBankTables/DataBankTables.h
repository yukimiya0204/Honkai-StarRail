#pragma once

#include "../../../LightConeTable.h"

class DataBankTables : public LightConeTable {
public:
    DataBankTables();
    ~DataBankTables();

    void Inititalize(int* level) override;
    float getUltDmgBoostTables() const { return DataBank_UltDmgBoostTable.Get(); }

private:
    TrajectoryTable DataBank_UltDmgBoostTable;
};
