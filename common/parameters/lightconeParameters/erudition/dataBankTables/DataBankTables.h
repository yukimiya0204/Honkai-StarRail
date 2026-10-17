#pragma once

#include "../../../LightconeTable.h"

class DataBankTables : public lightconeTable {
public:
    DataBankTables();
    ~DataBankTables();

    void Inititalize(int* level) override;
    float getUltDmgBoostTables() const { return DataBank_UltDmgBoostTable.Get(); }

private:
    TrajectoryTable DataBank_UltDmgBoostTable;
};
