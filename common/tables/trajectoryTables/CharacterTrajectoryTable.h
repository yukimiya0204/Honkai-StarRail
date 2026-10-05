#include "TrajectoryTable.h"

#include "../../../character/Status.h"

class CharacterTrajectoryTable {
public:
    virtual void Inititalize(Status* status) = 0;
private:
    Status* status;
};
