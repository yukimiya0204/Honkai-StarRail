#pragma once

#include "characterParameters/TrajectoryTable.h"
#include "../../character/Status.h"

class CharacterTable {
public:
    virtual void Inititalize(Status* status) = 0;
private:
    Status* status;
};
