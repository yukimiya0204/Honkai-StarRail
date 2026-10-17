#pragma once

#include "../../../LightconeTable.h"

class ThisIsMeTables : public lightconeTable {
public:
    ThisIsMeTables();
    ~ThisIsMeTables();

    void Inititalize(int* level) override;
    float getDefBoostTables() const { return ThisIsMe_DefBoostTable.Get(); }
    float getMagnificationTables() const { return ThisIsMe_MagnificationTable.Get(); }

private:
    TrajectoryTable ThisIsMe_DefBoostTable;
    TrajectoryTable ThisIsMe_MagnificationTable;
};
