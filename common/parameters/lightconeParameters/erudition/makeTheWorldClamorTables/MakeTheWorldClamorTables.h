#pragma once

#include "../../LightconeParameterTable.h"
#include "../../../LightconeTable.h"

class MakeTheWorldClamorTables : public lightconeTable {
public:
    MakeTheWorldClamorTables();
    ~MakeTheWorldClamorTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return MakeTheWorldClamor_EPTable.Get(); }
    float getUltDmgBoostTables() const { return MakeTheWorldClamor_UltDmgBoostTable.Get(); }

private:
    LightconeTable MakeTheWorldClamor_EPTable;
    LightconeTable MakeTheWorldClamor_UltDmgBoostTable;
};
