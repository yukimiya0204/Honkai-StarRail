#pragma once

#include "../../../LightconeTable.h"

class FineFruitTables : public lightconeTable {
public:
    FineFruitTables();
    ~FineFruitTables();

    void Inititalize(int* level) override;
    float getEPTables() const { return FineFruit_EPTable.Get(); }

private:
    TrajectoryTable FineFruit_EPTable;
};
