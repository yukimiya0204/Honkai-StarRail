#pragma once

#include "../../../LightconeTable.h"

class MultiplicationTables : public lightconeTable {
public:
    MultiplicationTables();
    ~MultiplicationTables();

    void Inititalize(int* level) override;
    float getActionPointsTables() const { return Multiplication_ActionPointsTable.Get(); }

private:
    TrajectoryTable Multiplication_ActionPointsTable;
};
