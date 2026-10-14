#pragma once

#include "../../../LightConeTable.h"
class FineFruitTables : public LightConeTable {
public:
    FineFruitTables();
    ~FineFruitTables();

    void Inititalize(int* level) override;
    
    TrajectoryTable FineFruit_EPTable;
};

