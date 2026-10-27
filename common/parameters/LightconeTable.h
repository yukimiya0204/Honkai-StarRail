#pragma once

#include "characterParameters/TrajectoryTable.h"

class lightconeTable {
public:
    virtual void Inititalize(int* level) = 0;
protected:
    int* level;
};
