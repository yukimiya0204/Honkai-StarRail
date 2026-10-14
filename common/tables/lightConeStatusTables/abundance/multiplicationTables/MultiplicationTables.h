#pragma once

#include "../../../LightConeTable.h"
class MultiplicationTables : public LightConeTable {
public:
    MultiplicationTables();
    ~MultiplicationTables();

    void Inititalize(int* level) override;
    
    TrajectoryTable Multiplication_ActionPointsTable;
};

