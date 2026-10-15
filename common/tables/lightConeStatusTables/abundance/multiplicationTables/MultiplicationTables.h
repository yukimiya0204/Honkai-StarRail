#pragma once

#include "../../../LightConeTable.h"

class MultiplicationTables : public LightConeTable {
public:
    MultiplicationTables();
    ~MultiplicationTables();

    void Inititalize(int* level) override;
    float getActionPointsTables() const { return Multiplication_ActionPointsTable.Get(); }

private:
    TrajectoryTable Multiplication_ActionPointsTable;
};
