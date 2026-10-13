#pragma once

#include "trajectoryTables/TrajectoryTable.h"

class LightConeTable {
public:
    virtual void Inititalize(int* level) = 0;
private:
    int* level;
};
