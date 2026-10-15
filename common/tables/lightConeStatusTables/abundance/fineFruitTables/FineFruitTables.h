#pragma once

#include "../../../LightConeTable.h"

class FineFruitTables : public LightConeTable {
public:
    FineFruitTables();
    ~FineFruitTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return FineFruit_EPTable.Get(); }

private:
    TrajectoryTable FineFruit_EPTable;
};
