#pragma once

#include "../../../LightConeTable.h"

class MakeTheWorldClamorTables : public LightConeTable {
public:
    MakeTheWorldClamorTables();
    ~MakeTheWorldClamorTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return MakeTheWorldClamor_EPTable.Get(); }
    float getUltDmgBoostTables() const { return MakeTheWorldClamor_UltDmgBoostTable.Get(); }

private:
    TrajectoryTable MakeTheWorldClamor_EPTable;
    TrajectoryTable MakeTheWorldClamor_UltDmgBoostTable;
};
